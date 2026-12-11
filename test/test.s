.segment "CODE"

    LDA #$10
    LDX #$05
    LDY #$03

    STA $20
    STX $21
    STY $22

    INX
    INY

    ADC #$05

    JMP $8000
