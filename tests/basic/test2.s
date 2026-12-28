.segment "CODE"

    ; Absolute indexed
    LDA $0400,X
    STA $0400,Y

    ; Arithmetic and flags
    CLC
    ADC #$05
    CMP #$15

    ; Conditional branching
    BEQ equal
    BNE not_equal

equal:
    LDA #$FF
    JMP continue

not_equal:
    LDA #$00

continue:
    ; Stack operations
    PHA
    LDA #$42
    PLA

    ; Subroutine
    JSR subroutine

    ; Indirect addressing
    LDX #$00
    LDA ($20,X)

    ; Indirect indexed
    LDY #$02
    LDA ($20),Y

    ; Loop
    LDX #$05

loop:
    DEX
    BNE loop

    ; Finish
    BRK

subroutine:
    LDA #$55
    STA $23
    RTS
