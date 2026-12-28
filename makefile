ARCH := none
ARCH_TREE := none
BSP := none
ADDONS := none
PARSER := none
FAMILY := none


CSRC_C = $(shell find ./src/arch/$(ARCH_TREE)/$(ARCH) -name "*.c") \
 hal_api.c  $(shell find ./src/arch/$(ARCH_TREE)/bsp/$(BSP) -name "*.c")\
 $(shell find ./src/memory -name "*.c")\
 $(shell find ./src/control -name "*.c") \
 $(shell find ./src/aag_drivers -name "*.c") \
 $(shell find ./src/ui -name "*.c") 



ifeq ($(PARSER),dtb)
  CSRC_C += ./src/arch/$(ARCH_TREE)/dtb.c
endif

CSRC_C += $(shell find ./src/arch/$(ARCH_TREE)/c_drivers -name "*.c")
ifeq ($(ADDONS),sbi)
	CSRC_C += $(shell find ./src/arch/risc_v/sbi -name "*.c") 
endif


CSRC_S = $(shell find ./boot/$(ARCH_TREE)/$(ARCH) -name "*.s") \
 $(shell find ./src/arch/$(ARCH_TREE)/$(ARCH) -name "*.s") \
 $(shell find ./src/arch/$(ARCH_TREE)/bsp/$(BSP) -name "*.s")


CSRC = $(CSRC_C) $(CSRC_S)

CTAR = $(patsubst %.c, bin/%.o, $(notdir $(CSRC_C))) \
        $(patsubst %.s, bin/%.o, $(notdir $(CSRC_S)))

CFLG = -nostdinc -nostdlib -Winline -fPIC \
        -fdebug-prefix-map=$(CURDIR)=. -ffile-prefix-map=$(CURDIR)=. \
        -mno-relax -O3 

TAR = none
AR_BIN = none


ifeq ($(ARCH),rv32)
  CFLG += -march=rv32gc -mabi=ilp32d -mcmodel=medany 
	TAR = --target=riscv32-unknown-elf
	AR_BIN = rv32_hal.a
	ARCH_TREE := risc_v
else ifeq ($(ARCH),rv64)
  CFLG += -march=rv64gc -mabi=lp64 -mcmodel=medany 
	ARCH_TREE = risc_v
	AR_BIN = rv64_hal.a
	TAR = --target=riscv64-unknown-elf
  AR_BIN = rv64_hal.a
else ifeq ($(ARCH),x86_32)
  CFLG += -march=$(FAMILY)
	TAR = --target=$(FAMILY)-unknown-none-elf
	ARCH_TREE := x86
	AR_BIN = x86_32_$(FAMILY)_hal.a
	ASM_FLG = -f elf32
	CSRC_ASM := $(shell find ./src/arch/$(ARCH_TREE)/$(ARCH) -name "*.asm") $(shell find ./src/arch/$(ARCH_TREE)/bsp/$(BSP) -name "*.asm")
	CTAR += $(patsubst %.asm, bin/%.o, $(notdir $(CSRC_ASM)))
	CSRC += $(CSRC_ASM)
endif


ifeq ($(ADDONS),sbi)
  CFLG += -D SBI 
endif

ifeq ($(PARSER),dtb)
  CFLG += -D DTB
endif


CFLG += $(EXTRA_CFLAGS)



arch:
	@bash -c 'source choices.sh; \
	choice=$$(printf "%s\n" $$CHOICES | fzf); \
	[ -z "$$choice" ] && echo "Canceled" && exit 1; \
	[ "$$choice" = x86_32 ] && family=$$(printf "%s\n" $$FAMILY_x86_32 | fzf); \
	state="PARSER_CHOICES_$$choice";\
	parse=$$(printf "%s\n" $${!state} none | fzf); \
	state="ADDONS_CHOICES_$$choice"; \
	addons=$$(printf "%s\n" $${!state} none | fzf); \
	state="BSP_CHOICES_$$choice"; \
	bsp=$$(printf "%s\n" $${!state} none | fzf); \
	echo $$bsp $$parse $$addons;\
	if [ -n "$$choice" ]; then \
		$(MAKE) clean all ARCH=$$choice PARSER=$$parse ADDONS=$$addons BSP=$$bsp FAMILY=$$family;\
	else \
		echo "Canceled"; \
	fi'

CC := clang
INCDIRS := -I$(CURDIR)/include -I$(CURDIR)/include/arch/$(ARCH_TREE)/bsp/$(BSP) -I$(CURDIR)/include/arch/$(ARCH_TREE)/$(ARCH) -I$(CURDIR)/include/arch/$(ARCH_TREE)
AR := llvm-ar

.PHONY: all clean  ecomp comp

all: ecomp comp

ecomp:
	@mkdir -p bin

VPATH := $(sort $(dir $(CSRC)))

bin/%.o: %.c
	$(CC) $(TAR) $(CFLG) $(INCDIRS) -c $< -o $@

bin/%.o: %.s
	$(CC) $(TAR) $(CFLG) $(INCDIRS) -c $< -o $@

bin/%.o: %.asm
	nasm $(ASM_FLG) $(INCDIRS)  $< -o $@



comp: $(CTAR)
	@echo "Objects successfully compiled in folder bin"
	$(AR) rcs $(AR_BIN) $(CTAR)

clean:
	rm -rf bin $(AR_BIN)




