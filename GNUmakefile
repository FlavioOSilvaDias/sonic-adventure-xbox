# the port's targets beside the decompilation's: make reads this before
# Makefile, so make xbox, make xbox-disc and make pc need no -f

# make xbox's settings for host.txt, which pc.mk hands to run.sh. Makefile
# refuses a setting on the command line that its own list lacks, and override
# gives this one another origin than the command line
override XBOX_SETTINGS := $(value XBOX_SETTINGS)

include Makefile
include pc.mk
