CSRC_C := $(shell find ./kernel -name "*.c")
CSRC_S := $(shell find ./kernel -name "*.s")
CSRC   := $(CSRC_C) $(CSRC_S)

FAMILY = i686 #for now

CTAR := $(patsubst %.c, bin/%.o, $(notdir $(CSRC_C))) \
        $(patsubst %.s, bin/%.o, $(notdir $(CSRC_S)))

CFLG := -nostdinc -nostdlib -Winline -fPIC \
        -fdebug-prefix-map=$(CURDIR)=. -ffile-prefix-map=$(CURDIR)=. \
        -mno-relax  -O3 


ARCH :=	rv64
ARCH_TREE := risc_v
CC := clang
INCDIRS := -I$(CURDIR) -I$(CURDIR)/../include
AR := llvm-ar


TAR := --target=riscv64-unknown-elf
AR_BIN := rv64_kernel.a


ifeq ($(ARCH),rv32)
  CFLG += -march=rv32gc -mabi=ilp32d -mcmodel=medany -D DTB 
	TAR := --target=riscv32-unknown-elf
	AR_BIN := rv32_kernel.a
	ARCH_TREE := risc_v
#-D DTB IS CURRENTLY THE ONLY WAY TO USE IT OUT THERE
else ifeq ($(ARCH),rv64)
  CFLG += -march=rv64gc -mabi=lp64 -mcmodel=medany -D DTB 
	ARCH_TREE := risc_v
#-D DTB IS CURRENTLY THE ONLY WAY TO USE IT OUT THERE
else ifeq ($(ARCH),x86_32)
  CFLG += -march=$(FAMILY)
	TAR := --target=i386-unknown-none-elf
	AR_BIN := x86_32_kernel.a
  ARCH_TREE := x86
endif

CHOICES = rv64 rv32 x86_32
FAMILY_x86_32 = i686
arch:
	@choice=$$(printf '%s\n' $(CHOICES) | fzf); \
	[ "$$choice" = x86_32 ] && family=$$(printf "%s\n" $$FAMILY_x86_32 | fzf); 
	if [ -n "$$choice" ]; then \
		$(MAKE) clean all ARCH=$$choice FAMILY=$$family; \
	else \
		echo "Canceled"; \
	fi


.PHONY: all clean ecomp comp

all: clean ecomp comp

ecomp:
	$(set -e)
	@clear
	@mkdir -p bin
	@echo $(ARCH)

VPATH := $(sort $(dir $(CSRC)))

bin/%.o: %.c
	$(CC) $(TAR) $(CFLG) $(INCDIRS) -c $< -o $@

bin/%.o: %.s
	$(CC) $(TAR) $(CFLG) $(INCDIRS) -c $< -o $@


comp: $(CTAR)
	@echo "Objects successfully compiled in folder bin"
	$(AR) rcs $(AR_BIN) $(CTAR)

clean:
	rm -rf bin $(AR_BIN)