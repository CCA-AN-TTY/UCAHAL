nasm -f bin NBOOT1.asm -o NBOOT1.bin 
nasm -f bin NBOOT2.asm -o NBOOT2.bin 

cat NBOOT1.bin NBOOT2.bin > boot.bin

rm NBOOT1.bin
rm NBOOT2.bin