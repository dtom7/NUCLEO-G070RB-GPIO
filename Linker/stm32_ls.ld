ENTRY(Reset_Handler)

MEMORY
{
	FLASH(rx):ORIGIN =0x08000000,LENGTH =128K
	SRAM(rwx):ORIGIN =0x20000000,LENGTH =36K
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM);
 
__max_heap_size = 0x200;
__max_stack_size = 0x400;

SECTIONS
{   
    .text :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector_tbl)) 
        
        *(.text)           
        *(.text*)          
        *(.rodata)         
        *(.rodata*)       
        
        . = ALIGN(4);
        _etext = .;        
    } >FLASH
        
    .data :
    {
        . = ALIGN(4);
        _sdata = .;        
        *(.data)
        *(.data*)          
        . = ALIGN(4);
        _edata = .;        
    } > SRAM AT> FLASH     
        
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;         
        *(.bss)
        *(.bss*)           
        *(COMMON)          
        . = ALIGN(4);
        _ebss = .;         
    } > SRAM
}