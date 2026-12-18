ENTRY(start)
SECTIONS
 {
   . = 0x10000;
   .text : { *(.entry) *(.text) *(.rodata*) }
   .data : { *(.data) }
   .bss  : { *(.bss)  }
 }
