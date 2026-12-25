/* linker.ld —— 09-vector-table 的地图
 *
 * 与 08-bootloader 的差别：这是单镜像实验，占满整片 Flash（128K），
 * 没有 16K 上限 ASSERT。其余结构（KEEP 向量表 / .noinit / 溢出检查）沿用。
 *
 * STM32F103RBT6: Flash 128K @ 0x08000000, SRAM 20K @ 0x20000000（RM0008 ch4）
 */

ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 128K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 20K
}

/* 栈顶 = SRAM 末尾。vector.c 第 0 项填的就是 &（这个符号）。
 * 上电时硬件把向量表第 0 个字装进 MSP，然后才读第 1 个字进 PC。 */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    /* ---- 向量表：必须钉在 Flash 首地址 --------------------------------
     * 0x08000000 -> MSP    0x08000004 -> PC
     * KEEP：--gc-sections 从 entry 出发做可达性分析，向量表没有任何代码
     * 引用它，不 KEEP 就会被当垃圾丢掉（01-bare-metal 的 linker-nokeep.ld
     * 实测过：链接不报错，镜像第 0 个字变成代码指令，上电即崩）。
     */
    .isr_vector : {
        . = ALIGN(128);
        _svector = .;
        KEEP(*(.isr_vector))
        . = ALIGN(4);
        _evector = .;

        ASSERT(_svector == ORIGIN(FLASH),
               "向量表不在 Flash 首地址：硬件取不到 MSP/PC")
        ASSERT(_evector - _svector >= 64,
               "向量表不足 16 个字：系统异常都放不下")
    } > FLASH

    .text : {
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    /* .data：VMA 在 RAM、LMA 在 Flash —— Reset_Handler 靠下面三个符号搬运 */
    .data : {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH
    _sidata = LOADADDR(.data);

    /* .bss：不占 Flash，靠 Reset_Handler 清零 */
    .bss : {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    .flash_overflow_check : {
        ASSERT(. <= ORIGIN(FLASH) + LENGTH(FLASH), "FLASH overflow!")
    } > FLASH

    /DISCARD/ : {
        *(.comment)
        *(.note*)
        *(.eh_frame*)
        *(.ARM.exidx*)
    }
}
