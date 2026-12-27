set -e
cd ..
make arch
cd test
echo "KERNEL" 
mkdir -p bin
name="OS"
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

if [ "$choice" = "x86_32" ]; then \
  boot_points="bios"
	boot_point=$(printf '%s\n' $boot_points | fzf); 
  families="i686"
  family=$(printf '%s\n' $families | fzf); 
  cd ../boot/x86/x86_32 
  bash comp.sh
  cd ../../../test
fi

echo "LINK"

if [ "$choice" = "rv64" ]; then \
  ld.lld -mno-relax -m elf64lriscv -T arch/risc_v/linker.ld --start-group  ../bin/boot.o ../rv64_hal.a \
  rv64_kernel.a --end-group \
  -o ./bin/$name.elf 
elif [ "$choice" = "rv32" ]; then \
  ld.lld -mno-relax -m elf32lriscv -T arch/risc_v/linker.ld --start-group  ../bin/boot.o ../rv32_hal.a \
  rv32_kernel.a --end-group \
  -o ./bin/$name.elf
elif [ "$choice" = "x86_32" ]; then \
  ld.lld -m "elf_i386" -T arch/x86/x86_32/$boot_point/linker.ld --start-group ../boot/x86/x86_32/boot.o "../x86_32_${family}_hal.a" \
  x86_32_kernel.a --end-group \
  -o ./bin/OS.elf 
  cp ./bin/OS.elf iso_test_root/boot/$name.elf

  xorriso -as mkisofs -R -r -J -b boot/limine/limine-bios-cd.bin \
        -no-emul-boot -boot-load-size 4 -boot-info-table -hfsplus \
        --protective-msdos-label \
        iso_test_root -o $name.iso
    
  limine/bin/limine bios-install $name.iso
  

else 
  echo "THIS ARCH IS NOT SUPPORTED"
fi

