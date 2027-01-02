"""Write a gameplay source of the game with its rewrites at their original side.

Usage: pcoriginal.py SOURCE OUT

The Xbox port's reference is the matching C, which SHC compiles to the disc's
bytes. make xbox defines NONMATCHING, whose guards also hold upstream's faster
C for the Dreamcast, so this takes those guards back: OUT gets SOURCE with the
#ifdef NONMATCHING of each guard that has an #else made an #if 0, and a line
marker, so the compiler names SOURCE in its messages. These keep their
non-matching side:

- a guard without an #else, which only adds: a declaration, a repair, or the
  split frame's second picture. ADDED names the few that are a shortcut
  instead, and go
- a guard whose comment repairs a fault of the image's
- a guard outside any function: a declaration or a macro. SCOPE names the few
  the functions' original sides need, by their first line of code, and go
- a guard KEEP names by its first line of code, past its comments, or KEEP_IN
  by its function

It fails where a name in a list matches no guard, as after a merge. pc.mk's
PC_ORIGINAL_C lists the sources.
"""

import re
import sys
from pathlib import Path

# the non-matching sides the port keeps, by source
KEEP = {
    'src/path/path.c': [
        # the search from a mark, which its two partners without an #else
        # share: it adds the same lengths in the same order
        'for (i = search_start(path, sample, &sum), point = &path->points[i];;',
        # no unit vector of a repeated point's 0, and no read past the points
        'if (delta.x != 0.0F || delta.y != 0.0F || delta.z != 0.0F) {',
        'Float sum = 0.0F;',
    ],
    # player_join_path's result, which player.c's two guards below give
    'src/path/steps.c': ['if (!player_join_path(number, path)) {'],
    'src/collision/collision.c': ['} else {'],
    'src/collision/ground.c': [
        # the shadows' draws, which the split frame shows twice
        'scale = SHADOW_SCALE(1.0F, work->pos.y - height);',
        'scale = SHADOW_SCALE(scale, work->pos.y - floor);',
        'shadow_cast(pos->x, pos->y, pos->z, ang->z, ang->x, 0, scale, SHADOW_TWICE);',
        'if (shadow->below > query.pos.y - 20000.0F) {',
        'if (shadow->below > work->pos.y - 20000.0F) {',
    ],
    'src/player/player.c': [
        # a path's sample past a repeated point, and player_join_path's tests
        'if (player_path_sample(PLAYER_VARS(work)->arg.path, &sample)) {',
        'struct path_sample sample;',
        'player_records[player]->path_distance = sample.distance;',
    ],
    # code SHC's order of evaluation gives, where C leaves it open
    'src/player/tails.c': ['pad = &pad_records[PLAYER_VARS(work)->player];'],
    'src/player/effects.c': ['*speed_axis += ((rand() * RAND_SCALE) - 0.5F) * wobble;'],
}
# the guards without an #else that are a shortcut, by their first line of code
ADDED = {
    # a placement skipped by its kept reach
    'src/object/placement.c': ['reach--;'],
}
# the guards outside a function that go, by their first line of code
SCOPE = {
    # the near land's entries, which the lists' original sides read
    'src/collision/world.c': ['struct near_sphere {'],
}
# the guards, by function, that keep the models' seams, the draws and the
# split frame: the port's drawer and its second picture need them
KEEP_IN = {
    'src/collision/world.c': ['world_land_draw_visible'],
    'src/system/helpers.c': ['tree_find_node', 'model_weld'],
    'src/player/player.c': ['player_update_welds', 'player_mouth_destroy', 'player_mouth_step'],
    'src/player/sonic.c': ['sonic_step', 'sonic_draw'],
    'src/player/tails.c': ['tails_step', 'tails_wave_tails'],
    'src/player/amy.c': ['amy_set_hammer'],
    'src/player/big.c': ['big_step'],
    'src/player/e102.c': ['e102_draw'],
}
DIRECTIVE = re.compile(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)')
HEAD = re.compile(r'^[A-Za-z_][^;=]*?\b(\w+)\(')


def main():
    """Read SOURCE, write OUT."""
    if len(sys.argv) != 3:
        raise SystemExit(__doc__.split('\n\n')[1])
    source, out = sys.argv[1:]
    text, unused = original(source, Path(source).read_text(encoding='utf-8'))
    if unused:
        raise SystemExit(f'pcoriginal.py: {source}: no guard is {"; ".join(sorted(unused))}')
    Path(out).write_text(f'# 1 "{source}"\n{text}', encoding='utf-8')


def guards(lines):
    """Each outermost #ifdef NONMATCHING as its lines' numbers: the #ifdef, the #else or None, and the #endif."""
    stack = []
    for i, line in enumerate(lines):
        m = DIRECTIVE.match(line)
        if not m:
            continue
        if m[1] in ('ifdef', 'ifndef', 'if'):
            stack.append([i, None, line.split() == ['#ifdef', 'NONMATCHING']])
        elif m[1] in ('else', 'elif'):
            stack[-1][1] = i
        else:
            start, other, ours = stack.pop()
            if ours and not any(s[2] for s in stack):
                yield start, other, i


def function(lines, at):
    """The name of the function line at stands in, or None outside one."""
    for i in range(at - 1, -1, -1):
        if lines[i].startswith('}'):
            return None
        if lines[i] == '{':
            for head in range(i - 1, -1, -1):
                if m := HEAD.match(lines[head]):
                    return m[1]
    return None


def original(source, text):
    """Text with its guards taken back, and the names of the lists that matched none."""
    lines = text.split('\n')
    keep, added, scope, keep_in = (set(names.get(source, ())) for names in (KEEP, ADDED, SCOPE, KEEP_IN))
    unused = keep | added | scope | keep_in
    for start, other, end in guards(lines):
        side = '\n'.join(lines[start + 1 : other or end])
        comment = re.match(r'(?:\s*(?:#ifdef DREAMCAST\n)?\s*/\*.*?\*/)*', side, re.S)[0]
        code = side[len(comment) :].strip().split('\n')[0].strip()
        name = function(lines, start)
        unused -= {code, name}
        if other is None:
            take = code in added
        elif name is None:
            take = code in scope
        else:
            take = not (code in keep or name in keep_in or 'repairs' in comment)
        if take:
            lines[start] = '#if 0'
    return '\n'.join(lines), unused


if __name__ == '__main__':
    main()
