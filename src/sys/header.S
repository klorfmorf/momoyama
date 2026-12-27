/* ROM header and cartridge boot code */

    .section .data

    .word 0x80371240  /* PI speed */
    .word 0x0000000F  /* Clock rate */
    .word 0x80000400  /* Entry stub address */
#ifdef USA_0
    .word 0x00001449  /* libultra version (OS2.0I) */
#else
    .word 0x00001448  /* libultra version (OS2.0H) */
#endif
    .word 0, 0        /* Checksum (updated by tools/shared/checksum.py) */
    .word 0, 0

#if defined(JAPAN_0) || defined(JAPAN_1)
    /* Ganbare Goemon, in half-width katakana */
    .byte 0xB6, 0xDE, 0xDD, 0xCA, 0xDE, 0xDA, 0x20, 0xBA, 0xDE, 0xB4, 0xD3, 0xDD
    .ascii "        "
#else
    .ascii "MYSTICAL NINJA      "
#endif

    .word 0
    .ascii "\0\0\0N"  /* Cartridge */
    .ascii "G5"
#if defined(JAPAN_0) || defined(JAPAN_1)
    .ascii "J"
#elif defined(EUROPE)
    .ascii "P"
#else
    .ascii "E"
#endif
#ifdef JAPAN_1
    .byte 1           /* Revision */
#else
    .byte 0
#endif

    .incbin "rsp/ipl3.bin"
