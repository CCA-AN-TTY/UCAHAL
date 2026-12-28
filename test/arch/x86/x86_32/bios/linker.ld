OUTPUT_ARCH( "x86_32" )
ENTRY(_start)

SECTIONS
{
  . = 0x200000; 
  _start = . ;


  .text : {
    *(.multiboot2*)
    *(.text*)
  }

  . = ALIGN(0x1000) ;

  _text_end = . ;

  .rodata : {
    *(.rodata*)
  }

  . = ALIGN(0x1000) ;

  _rodata_end = . ;


  .data : {
    *(.data*)
  }

  . = ALIGN(0x1000) ;

  _data_end = . ;

  .bss : {
    *(.bss*)
    *(COMMON)
  }
  
  . = ALIGN(0x1000) ;

  _end = . ;
}




