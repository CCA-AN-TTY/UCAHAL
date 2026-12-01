set -e
cd ..
choices="rv64 rv32"
choice=$(printf '%s\n' $choices | fzf); \
if [ -n "$choice" ]; then \
	make clean all ARCH=$choice; \
else \
	echo "Canceled"; \
fi
make clean all ARCH=$choice
cd test
echo "KERNEL" 
mkdir -p bin


make clean all ARCH=$choice

echo "ARCH"
echo $choice


echo "LINK"

if [ "$choice" == "rv64" ]; then \
ld.lld -mno-relax -m elf64lriscv -T linker.ld --start-group  ../bin/boot.o ../rv64_sifive_hal.a \
rv64_kernel.a --end-group \
-o ./bin/OS.elf 
elif [ "$choice" == "rv32" ]; then \
ld.lld -mno-relax -m elf32lriscv -T linker.ld --start-group  ../bin/boot.o ../rv32_sifive_hal.a \
rv32_kernel.a --end-group \
-o ./bin/OS.elf
else 
echo "THIS ARCH IS NOT SUPPORTED"
fi

