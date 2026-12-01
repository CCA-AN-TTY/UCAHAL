

choices="rv64 rv32"
choice=$(printf '%s\n' $choices | fzf); 


if [ "$choice" == "rv64" ]; then \
qemu-system-riscv64 \
  -bios ./bios/rv64/opensbi-riscv64-generic-fw_dynamic.bin \
  -m 256M \
  -kernel ./bin/OS.elf \
  -nographic \
  -machine sifive_u\
  -smp 2 
elif  [ "$choice" == "rv32" ]; then \
qemu-system-riscv32 \
  -bios ./bios/rv32/opensbi-riscv32-generic-fw_dynamic.bin \
  -m 256M \
  -kernel ./bin/OS.elf \
  -nographic \
  -machine sifive_u \
  -smp 2 
else 
echo "ERROR. ARCH IS NOT SUPPORTED"
fi

