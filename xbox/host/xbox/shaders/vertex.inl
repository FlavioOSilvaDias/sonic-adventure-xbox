// the Xbox host's vertex program, by hand in NV_vertex_program 1.1, which
// vp20compiler takes as Cg's output, so that every constant is the host's
// (Cg's own literals went to c[0], which the host didn't load).
//
// its vertices are the renderer's as they come (struct host_vertex, 28
// bytes): v[0] x, y and rhw, v[8] u and v, v[3] the base color, v[4] the
// offset color, its alpha the PowerVR's vertex fog. for each vertex
// (video.c's head):
// - the position: x and y in pixels, times the display's pixels to the
//   game's 640 by 480 (1 and 1, or 2 and 1.5 at 720p), floored to the
//   NV2A's grid, rhw moved along the triangle's plane with them (video.c's
//   GRID); the depth of rhw (depth_next's pieces, linear in rhw), w = 1/rhw,
//   rhw kept above 1e-7;
// - the texture coordinates scaled to the stored texture;
// - the base color's alpha forced to 1 where the polygon ignores it, and the
//   offset color where it has none;
// - the fog's texture coordinate, TEXCOORD1, for the fog texture on stage 1,
//   which gives a pixel its fog's share (video.c's fog): s over q is the
//   table's place for the pixel's own rhw, s = A + B * w over q = w, which
//   across a triangle is A times rhw, linear on the screen as the PowerVR's
//   is, plus B; or the vertex's fog on a ramp, s = A + V * the offset
//   color's alpha over q = 1.
//
// the constants, which video.c loads (at 96 + n):
//   c[0]  1, 0, 0.5, 16
//   c[1]  the depth's knee, its scale below, its scale above, the depth there
//   c[2]  the depth's top, the grid's epsilon, 1e-7, 255.9999
//   c[6]  the depth's bottom piece: the rhw it reaches, its scale, the depth
//         there (video.c's depth_next: the 2D layers far behind the 3D); and
//         the most the grid moves rhw, a share of it
//   c[7]  0, 0, a grid step in the display's pixels, 0
//   c[3]  the texture's u and v scales, 0, 1                     (a draw's)
//   c[4]  the fog's A, B and V, and 1 where the base color's alpha is
//         ignored                                                 (a draw's)
//   c[5]  the fog's q: its share of w, and its constant; 0; 1 where the
//         offset color counts                                     (a draw's)
//   c[72] to c[74]  a model's transform (a host_item's): the rows that give
//         a point's x and y on the screen, each times its depth z, and z.
//         for vertices already on the screen, the rows of x, y and 1
//   c[75] 1, 0 for a model's vertices, whose rhw is 1 / z, and 0, 1 for
//         those on the screen, whose third coordinate is rhw
//   c[78] the game's pixels to the grid's steps, x and y, and back
//   c[85], c[86]  the rows of A^-T that give a normal's q, x and y, or 0
//   c[87] u = A^-1 t
// and v[2] is a model's normal, CMP (video.c's video_normals)
// the position: a model's point through its transform, x and y over z and
// rhw 1 / z, or a vertex on the screen as it is
// x and y on the NV2A's grid, floored, and rhw moved with them along the
// triangle's plane (video.c's GRID): the NV2A truncates them to 1/16 of a
// pixel and keeps the depth, which tilts a triangle; on a wall far off along
// the view by more than a poster's 0.01 units in front of it. c[78].xy are
// the game's pixels to the grid's steps, .zw back, and c[7].z a step in the
// display's pixels; off the grid (the menus, the HUD) a step is so fine
// that nothing moves. a plane's rhw is linear on the screen, its change a
// pixel q's x and y over n . (p + u), of the face's normal n, v[2], q =
// A^-T n of the transform's 3 by 3 A, and u = A^-1 t of its translation,
// c[85] to c[87]; kept within c[6].w of rhw, for a plane seen edge-on.
// c[85] and c[86] are 0 for the vertices on the screen, which the CPU put
// on the grid; c[2].y, added before the floor, keeps them there
// the depth: rhw's mapping (video.c's depth_next), its bottom piece under
// c[6].x, the piece above to the knee, c[1].x, and the piece past it
0x00000000, 0x00f5001b, 0x0836186c, 0x28a007f8,
0x00000000, 0x00f5201b, 0x0836186c, 0x24a007f8,
0x00000000, 0x00f5401b, 0x0836186c, 0x22a007f8,
0x00000000, 0x0400001b, 0x08361202, 0x90a107f8,
0x00000000, 0x0040001b, 0xa5ff486c, 0x2ca007f8,
0x00000000, 0x005560ff, 0xa400186c, 0x21a007f8,
0x00000000, 0x009560aa, 0x08aa1bfe, 0x91a007f8,
0x00000000, 0x0055c01b, 0xa436186c, 0x2c6007f8,
0x00000000, 0x006c401b, 0x64361154, 0x3c6007f8,
0x00000000, 0x0a00001b, 0x08361001, 0x907407f8,
0x00000000, 0x00600000, 0x64361555, 0xd86007f8,
0x00000000, 0x0a00001b, 0x08361101, 0x907407f8,
0x00000000, 0x00600055, 0x64361555, 0xd46007f8,
0x00000000, 0x004ce01b, 0x6554186c, 0x2070c800,
0x00000000, 0x0055c01b, 0x6576186c, 0x2c8007f8,
0x00000000, 0x0060001b, 0x8436146e, 0x9c8007f8,
0x00000000, 0x0076e01b, 0x0836106c, 0x3e9007f8,
0x00000000, 0x00a0041b, 0x0837286c, 0x219007f8,
0x00000000, 0x0400001b, 0x08361302, 0x509107f8,
0x00000000, 0x00b6a41b, 0x0836186c, 0x285007f8,
0x00000000, 0x00b6c41b, 0x0836186c, 0x245007f8,
0x00000000, 0x0040001b, 0x55ff286c, 0x2c5007f8,
0x00000000, 0x00400000, 0x5401086c, 0x285007f8,
0x00000000, 0x00800055, 0x54ab0801, 0x585007f8,
0x00000000, 0x004cc0ff, 0xa5fe186c, 0x225007f8,
0x00000000, 0x01200000, 0x5554a86c, 0x285007f8,
0x00000000, 0x01400000, 0x5754a86c, 0x285007f8,
0x00000000, 0x006000ff, 0xa4361001, 0x51a007f8,
0x00000000, 0x014c40ff, 0xa554186c, 0x280007f8,
0x00000000, 0x0400001b, 0x08361000, 0x100407f8,
0x00000000, 0x00200055, 0x0436106c, 0x20701800,
0x00000000, 0x006cc000, 0x04361400, 0x384007f8,
0x00000000, 0x004c2000, 0x44aa186c, 0x281007f8,
0x00000000, 0x006cc000, 0x143612a8, 0x381007f8,
0x00000000, 0x004cc000, 0x04aa186c, 0x244007f8,
0x00000000, 0x016cc000, 0x0400186c, 0x224007f8,
0x00000000, 0x00600055, 0x44361400, 0x514007f8,
0x00000000, 0x008000aa, 0x45fe8800, 0x581007f8,
0x00000000, 0x006c2000, 0x04361400, 0x341007f8,
0x00000000, 0x008c2055, 0x15541bfc, 0x341007f8,
0x00000000, 0x016c2000, 0x0c00086c, 0x221007f8,
0x00000000, 0x00600055, 0x14361400, 0x511007f8,
0x00000000, 0x008000aa, 0x15fe2800, 0x581007f8,
0x00000000, 0x012c4000, 0x1400186c, 0x20702800,
0x00000000, 0x004c721b, 0x0836186c, 0x2070c848,
0x00000000, 0x002c601b, 0x0c36106c, 0x20703848,
0x00000000, 0x008c8055, 0x04aa1800, 0x382007f8,
0x00000000, 0x008c88ff, 0x09541800, 0x90708850,
0x00000000, 0x002c0055, 0x0c36106c, 0x20706850,
0x00000000, 0x008ca055, 0x04001954, 0x30701850,
0x00000000, 0x004ca81b, 0x09fe186c, 0x2070e820,
0x00000000, 0x002c0055, 0x0c36106c, 0x20701820,
0x00000000, 0x0020061b, 0x0836106c, 0x2fa007f8,
0x00000000, 0x014c86ff, 0x09fe186c, 0x21a007f8,
0x00000000, 0x0020001b, 0xa436106c, 0x2070f819,
