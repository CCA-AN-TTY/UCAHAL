set -e
cd ..
make arch
cd test
echo "KERNEL" 
mkdir -p bin

choices="rv64 rv32 x86_32"
choice=$(printf '%s\n' $choices | fzf); \
if [ -n "$choice" ]; then \
	make clean all ARCH=$choice; \
else \
	echo "Canceled"; \
fi

make clean all ARCH=$choice

echo "ARCH"
echo $choice


echo "LINK"

if [ "$choice" == "rv64" ]; then \
ld.lld -mno-relax -m elf64lriscv -T arch/risc_v/linker.ld --start-group  ../bin/boot.o ../rv64_hal.a \
rv64_kernel.a --end-group \
-o ./bin/OS.elf 
elif [ "$choice" == "rv32" ]; then \
ld.lld -mno-relax -m elf32lriscv -T arch/risc_v/linker.ld --start-group  ../bin/boot.o ../rv32_hal.a \
rv32_kernel.a --end-group \
-o ./bin/OS.elf
elif [ "$choice" == "x86_32" ]; then \
ld.lld -m32 -T arch/x86/linker.ld --start-group  ../bin/boot.o ../x86_32_hal.a \
x86_32_kernel.a --end-group \
-o ./bin/OS.elf 
else 
echo "THIS ARCH IS NOT SUPPORTED"
fi

