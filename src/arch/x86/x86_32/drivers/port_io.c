#include "drivers/port_io.h"
void outb(unsigned short port, unsigned char data){
	asm volatile("outb %0, %1" : : "r"(data), "Nd"(port));
	return;
}

unsigned char inb(unsigned short port){
	unsigned char res;
	asm volatile("inb %1, %0" : "=r"(res) : "Nd"(port));
	return res;
}
