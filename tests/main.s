.segment "HEADER"
    .byte "NES", $1A        ; iNES signature
    .byte $02               ; 2 x 16KB PRG-ROM banks (32KB)
    .byte $01               ; 1 x 8KB CHR-ROM bank (8KB)
    .byte $01, $00          ; Mapper 0 (NROM), vertical mirroring
    .res 8, $00             ; Unused padding bytes

.segment "CODE"
RESET:
    SEI                     ; Disable IRQs
    CLD                     ; Clear decimal mode
    ; ... your game code here ...
Forever:
    JMP Forever

NMI:
    RTI

IRQ:
    RTI

.segment "VECTORS"
    .addr NMI               ; $FFFA - VBlank NMI vector
    .addr RESET             ; $FFFC - Reset vector
    .addr IRQ               ; $FFFE - IRQ/BRK vector

.segment "CHARS"
    .incbin "tiles.chr"     ; 8KB CHR graphics file (or .res 8192, $00 if blank)
