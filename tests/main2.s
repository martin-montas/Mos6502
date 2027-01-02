; NES Disassembler Test
; Mapper: 0 (NROM)
; PRG ROM: 16 KB
; Load address: $C000
.segment "HEADER"

.byte $4E, $45, $53, $1A ; NES magic number
.byte $01                ; 16 KB PRG ROM
.byte $01                ; 8 KB CHR ROM
.byte $00                ; Mapper 0, horizontal mirroring
.byte $00                ; Mapper flags
.byte $00, $00, $00, $00 ; Reserved
.byte $00, $00, $00, $00 ; Reserved

.segment "CODE"
    ; Your test program

.segment "VECTORS"
    ; Interrupt vectors

.segment "CHARS"
    ; CHR data
RESET:
    SEI
    CLD
    LDX #$FF
    TXS

    LDA #$00
    STA $0002
    STA $0200

    ; Zero page
    LDA $10
    STA $11
    LDX $12
    LDY $13

    ; Zero page indexed
    LDA $10,X
    STA $20,Y

    ; Absolute
    LDA $8000
    STA $0200
    JMP ABSOLUTE_TEST

ABSOLUTE_TEST:
    ; Absolute indexed
    LDA $8000,X
    STA $0200,Y

    ; Indirect indexed
    LDA ($20,X)
    LDA ($30),Y

    ; Indirect JMP
    JMP ($FFFC)

    ; Branch instructions
BRANCH_TEST:
    BEQ BRANCH_TEST
    BNE BRANCH_TEST
    BCC BRANCH_TEST
    BCS BRANCH_TEST
    BMI BRANCH_TEST
    BPL BRANCH_TEST
    BVC BRANCH_TEST
    BVS BRANCH_TEST

    ; Stack operations
    PHA
    PLA
    PHP
    PLP

    ; Register transfers
    TAX
    TAY
    TXA
    TYA
    TSX
    TXS

    ; Arithmetic
    CLC
    SEC
    ADC #$10
    SBC #$01
    CMP #$20

    ; Bitwise
    AND #$0F
    ORA #$80
    EOR #$FF

    ; Shifts
    ASL A
    LSR A
    ROL A
    ROR A

    ; Subroutine
    JSR SUBROUTINE
    JMP END

SUBROUTINE:
    INX
    DEX
    INY
    DEY
    RTS

END:
    NOP
    JMP END
