ARCH := rv64
ARCH_TREE := risc_v
BSP := virt
ADDONS := sbi
PARSER := dtb


CSRC_C = $(shell find ./src/arch/$(ARCH_TREE)/$(ARCH) -name "*.c") \
 $(shell find ./src/arch/$(ARCH_TREE)/c_drivers -name "*.c")\
 hal_api.c  $(shell find ./src/arch/$(ARCH_TREE)/bsp/$(BSP) -name "*.c")\
 $(shell find ./src/memory -name "*.c")\
 $(shell find ./src/control -name "*.c") \
 $(shell find ./src/aag_drivers -name "*.c") \
 $(shell find ./src/ui -name "*.c") 



ifeq ($(PARSER),dtb)
  CSRC_C += ./src/arch/$(ARCH_TREE)/dtb.c
endif

ifeq ($(ARCH_TREE),risc_v)
	ifeq ($(ADDONS),sbi)
		CSRC_C += $(shell find ./src/arch/risc_v/sbi -name "*.c") 
	endif
endif

CSRC_S := $(shell find ./boot/$(ARCH_TREE)/$(ARCH) -name "*.s") \
$(shell find ./src/arch/$(ARCH_TREE)/$(ARCH) -name "*.s") \
$(shell find ./src/arch/$(ARCH_TREE)/bsp/$(BSP) -name "*.s")

CSRC := $(CSRC_C) $(CSRC_S)

CTAR := $(patsubst %.c, bin/%.o, $(notdir $(CSRC_C))) \
        $(patsubst %.s, bin/%.o, $(notdir $(CSRC_S)))

CFLG = -nostdinc -nostdlib -Winline -fPIC \
        -fdebug-prefix-map=$(CURDIR)=. -ffile-prefix-map=$(CURDIR)=. \
        -mno-relax -O3 

TAR = --target=riscv64-unknown-elf
AR_BIN = rv64_hal.a


ifeq ($(ARCH),rv32)
  CFLG += -march=rv32gc -mabi=ilp32d -mcmodel=medany 
	TAR := --target=riscv32-unknown-elf
	AR_BIN := rv32_hal.a
	ARCH_TREE := risc_v
else ifeq ($(ARCH),rv64)
  CFLG += -march=rv64gc -mabi=lp64 -mcmodel=medany 
	ARCH_TREE := risc_v
	AR_BIN := rv64_hal.a
else ifeq ($(ARCH),x86_32)
  CFLG += -march=i686
	TAR := --target=i686-unknown-none-elf
	ARCH_TREE := x86
	AR_BIN := x86_32_hal.a
endif


ifeq ($(PARSER),dtb)
  CFLG += -D DTB
endif

CFLG += $(EXTRA_CFLAGS)

CHOICES := rv64 rv32 
PARSER_CHOICES := dtb none
ADDONS_CHOICES := sbi none
BSP_CHOICES := virt sifive_fu540 none

arch:
	@choice=$$(printf '%s\n' $(CHOICES) | fzf); \
	parse=$$(printf '%s\n' $(PARSER_CHOICES) | fzf); \
	addons=$$(printf '%s\n' $(ADDONS_CHOICES) | fzf); \
	bsp=$$(printf '%s\n' $(BSP_CHOICES) | fzf); \
	if [ -n "$$choice" ]; then \
		$(MAKE) clean all ARCH=$$choice PARSER=$$parse ADDONS=$$addons BSP=$$bsp; \
	else \
		echo "Canceled"; \
	fi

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


comp: $(CTAR)
	@echo "Objects successfully compiled in folder bin"
	$(AR) rcs $(AR_BIN) $(CTAR)

clean:
	rm -rf bin $(AR_BIN)




