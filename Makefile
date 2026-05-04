# https://stackoverflow.com/a/30142139


# basename for binary
BASEFN = test
# Final binary
BIN = $(BASEFN).tap
# Put all auto generated stuff to this build dir.
BLDIR = .
# Path to FUSE emulator
FUSE = fuse

C_OPTS := +zx -compiler=sdcc -clib=sdcc_iy --list --c-code-in-asm

L_OPTS := +zx -v -m -s -clib=sdcc_iy -startup=1 -create-app

# List of all .c source files.
C_SRCS := $(wildcard *.c)
# List of all .cpp source files.
ASM_SRCS := $(wildcard *.asm)

# All .c.o files go to build dir.
C_OBJS := $(C_SRCS:%.c=$(BLDIR)/%.c.o)
# All .c.o files go to build dir.
ASM_OBJS := $(ASM_SRCS:%.asm=$(BLDIR)/%.asm.o)

# Build target for every single object file.
$(BLDIR)/%.c.o : %.c
	zcc $(C_OPTS) -c $< -o $@

$(BLDIR)/%.asm.o : %.asm
	zcc $(C_OPTS) -c $< -o $@

# Actual target of the binary - depends on all .o files.
$(BLDIR)/$(BIN) : $(C_OBJS) $(ASM_OBJS)
	zcc $(L_OPTS) $(C_OBJS) $(ASM_OBJS) -o $(BLDIR)/$(BASEFN)

all : $(BLDIR)/$(BIN)
	@du -b $(BLDIR)/*.bin $(BLDIR)/*.tap

re : clean all

run : all
#	$(CSPECT) -w3 -vsync -zxnext -mmc=./assets/ $(BLDIR)/$(BIN)
	$(FUSE) $(BLDIR)/$(BIN)

.PHONY : clean
clean :
#	rm -f $(BLDIR)/$(BIN) $(BLDIR)/$(BASEFN).* $(C_OBJS) $(ASM_OBJS)
	rm -f $(BLDIR)/*.o $(BLDIR)/$(BASEFN)*

