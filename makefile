ARCH ?= rv64
ARCH_TREE ?= risc_v
BSP ?= sifive_fu540
ADDONS ?= sbi



CSRC_C := $(shell find ./src/arch/$(ARCH_TREE)/$(ARCH) -name "*.c") \
 hal_api.c  $(shell find ./src/arch/$(ARCH_TREE)/bsp/$(BSP) -name "*.c")\
 $(shell find ./src/memory -name "*.c")\
 $(shell find ./src/control -name "*.c") \
 $(shell find ./src/ui -name "*.c") \
 ./src/arch/$(ARCH_TREE)/spec.c
 
ifeq ($(ARCH_TREE),risc_v) && ($(ADDONS),sbi)
	CSRC_C += $(shell find ./src/arch/risc_v/sbi -name "*.c") 
else
endif

CSRC_S := $(shell find ./boot/$(ARCH_TREE)/$(ARCH) -name "*.s") $(shell find ./src/arch/$(ARCH_TREE)/$(ARCH) -name "*.s") $(shell find ./src/arch/$(ARCH_TREE)/bsp/$(BSP) -name "*.s")

CSRC   := $(CSRC_C) $(CSRC_S)

CTAR := $(patsubst %.c, bin/%.o, $(notdir $(CSRC_C))) \
        $(patsubst %.s, bin/%.o, $(notdir $(CSRC_S)))

CFLG := -nostdinc -nostdlib -Winline -fPIC \
        -fdebug-prefix-map=$(CURDIR)=. -ffile-prefix-map=$(CURDIR)=. \
        -mno-relax -mcmodel=medany -O3 

TAR := --target=riscv64-unknown-elf
AR_BIN := rv64_sifive_hal.a

ifeq ($(ARCH),rv32)
    CFLG += -march=rv32gc -mabi=ilp32d 
	TAR := --target=riscv32-unknown-elf
	AR_BIN := rv32_sifive_hal.a
	ARCH_TREE := risc_v
else ifeq ($(ARCH),rv64)
    CFLG += -march=rv64gc -mabi=lp64 
	ARCH_TREE := risc_v
endif

CHOICES := rv64 rv32
arch:
	@choice=$$(printf '%s\n' $(CHOICES) | fzf); \
	if [ -n "$$choice" ]; then \
		$(MAKE) clean all ARCH=$$choice; \
	else \
		echo "Canceled"; \
	fi





CC := clang
INCDIRS := -I$(CURDIR)/include -I$(CURDIR)/include/arch/$(ARCH_TREE)/bsp/$(BSP) -I$(CURDIR)/include/arch/$(ARCH_TREE)/$(ARCH) -I$(CURDIR)/include/arch/$(ARCH_TREE)
AR := llvm-ar

.PHONY: all clean  ecomp comp

all: clean ecomp comp

ecomp:
	@export ARCH=$(ARCH)
	@clear
	@mkdir -p bin

VPATH := $(sort $(dir $(CSRC)))

bin/%.o: %.c
	$(CC) $(TAR) $(CFLG) -D DTB $(INCDIRS) -c $< -o $@

bin/%.o: %.s
	$(CC) $(TAR) $(CFLG) -D DTB $(INCDIRS) -c $< -o $@


comp: $(CTAR)
	@echo "Objects successfully compiled in folder bin"
	$(AR) rcs $(AR_BIN) $(CTAR)

clean:
	rm -rf bin $(AR_BIN)




