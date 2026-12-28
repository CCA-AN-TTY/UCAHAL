cd limine
./bootstrap
./configure  --enable-bios --enable-bios-cd
make
cp bin/limine-bios-cd.bin ../iso_test_root/boot/limine/limine-bios-cd.bin
cp bin/limine-bio.sys ../iso_test_root/boot/limine/limine-bios.sys
cd ..


