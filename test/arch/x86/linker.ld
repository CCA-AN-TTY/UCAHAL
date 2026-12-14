OUTPUT_ARCH( "x86_32" )
ENTRY(_start)

SECTIONS
{
  . = 0x100000; 
  _start = . ;

  .text : {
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




