

choices="rv64 rv32 x86_32"
choice=$(printf '%s\n' $choices | fzf); 


if [ "$choice" = "rv64" ]; then \
qemu-system-riscv64 \
  -bios ./bios/rv64/opensbi-riscv64-generic-fw_dynamic.bin \
  -m 256M \
  -kernel ./bin/OS.elf \
  -nographic \
  -machine virt\
  -smp 4
elif  [ "$choice" = "rv32" ]; then \
qemu-system-riscv32 \
  -bios ./bios/rv32/opensbi-riscv32-generic-fw_dynamic.bin \
  -m 256M \
  -kernel ./bin/OS.elf \
  -nographic \
  -machine virt \
  -smp 4
elif [ "$choice" = "x86_32" ]; then \
qemu-system-i386 \
  -m 256M \
  -drive file=OS.iso,media=cdrom -d int
else 
echo "ERROR. ARCH IS NOT SUPPORTED"
fi

