/* RSP microcode from the SDK */

    .section .text

    .globl rspbootTextStart
rspbootTextStart:
    .incbin "rsp/rspboot.bin"
    .globl rspbootTextEnd
rspbootTextEnd:

    .globl gspF3DEX_fifoTextStart
gspF3DEX_fifoTextStart:
    .incbin "rsp/f3dex.bin"

    .globl aspMainTextStart
aspMainTextStart:
    .incbin "rsp/aspMain.bin"

    .section .rodata

    .globl gspF3DEX_fifoDataStart
gspF3DEX_fifoDataStart:
    .incbin "rsp/f3dex_data.bin"

    .globl aspMainDataStart
aspMainDataStart:
    .incbin "rsp/aspMain_data.bin"
