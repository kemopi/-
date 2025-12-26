ENTRY(loader)    /*从loader处加载程序*/
OUTPUT_FORMAT(elf32-i386)
OUTPUT_ARCH(i386:i386)

SECTIONS
{
  . = 0x0100000;

  /*多引导项头*/
  .text :
  {
    *(.multiboot)
    *(.text*)
    *(.rodata)
  }
  
  .data :
  {
    start_ctors = .;     /*这段是start_ctors和end_ctors*/
    KEEP(*( .init_array ));
    KEEP(*(SORT_BY_INIT_PRIORITY( .init_array.* )));
    end_ctors = .;

    *(.data)
  }
  .bss :
  {
    *(.bss)
  }

  /DISCARD/ : 
  {
    *(.fini_array*)
    *(.comment)
  } 
}
