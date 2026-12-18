# TODO

---


## how to write a disassebler based on gemini 

---

To build a disassembler that reads a .nes file and outputs clean assembly code that ca65 can re-assemble back into a working ROM, you follow a three-stage pipeline: parse the binary layout, decode the 6502 machine code, and emit ca65-compatible source files.

1. Parse the .nes Container

• Validate the header: Read the first 16 bytes and confirm bytes 0–3 equal 4E 45 53 1A (NES\x1A).
• Calculate section sizes: Read byte 4 for the number of 16 KB PRG banks (prg_size = header[4] * 16384) and byte 5 for the number of 8 KB CHR banks (chr_size = header[5] * 8192).


Check for a trainer: Check bit 2 of byte 6 (header[6] & 0x04); if set, skip an extra 512 bytes right after the 16-byte header before reading PRG.

• `Extract raw slices: Slice prg_data from the file, and save the remaining chr_data directly to a separate file (such as chr.bin) so ca65 can re-include it later without trying to disassemble pixel tiles as code.`

2. Decode the 6502 Machine Code (PRG)

• Map CPU addresses: For a standard NROM (Mapper 0) game with 16 KB PRG, map file offset 0x0000 to CPU address $C000 (mirrored at $8000); for 32 KB PRG, map 0x0000 to $8000.
• Read the interrupt vectors: Look at the final 6 bytes of prg_data (corresponding to $FFFA–$FFFF) as three 16-bit little-endian pointers:
	• $FFFA–$FFFB: NMI vector (runs every frame during VBlank).
	• $FFFC–$FFFD: RESET vector (the main entry point where execution starts).
	• $FFFE–$FFFF: IRQ/BRK vector.
• Trace code vs. data (Recursive Descent): Start decoding opcodes at the RESET, NMI, and IRQ addresses and follow every branch (BNE, BEQ), jump (JMP), and subroutine (JSR) to mark reachable code, leaving unreachable bytes (lookup tables, music, level maps) formatted as .byte directives so you don't corrupt data into fake instructions.
• Look up opcodes: Use a 256-entry 6502 opcode table to translate each opcode byte into its mnemonic, addressing mode, and operand length (1, 2, or 3 bytes).

3. Emit ca65-Ready Assembly & Linker Files

To make sure ca65 and ld65 can re-assemble your output back into a valid .nes file, generate these three files:
• disasm.s (Assembly Source):
	• Put the 16 header bytes into .segment "HEADER" using .byte directives.
	• Put decoded instructions and data tables into .segment "CODE", replacing raw jump addresses with labels like L_C045:.
	• Put the three vector labels (NMI, RESET, IRQ) into .segment "VECTORS" using .addr directives.
	• Put .incbin "chr.bin" into .segment "CHARS".
• nes.cfg (Linker Configuration): Write a matching ld65 memory map that places HEADER at offset 0, CODE starting at $8000 or $C000, VECTORS locked at $FFFA, and CHARS at the end.
• Rebuild commands: Run ca65 disasm.s -o disasm.o followed by ld65 disasm.o -C nes.cfg -o rebuilt.nes, then verify that rebuilt.nes matches the original file byte-for-byte.
Would you like a working starter script in Python that parses an NROM .nes header, extracts CHR, and disassembles PRG into a ca65-ready .s file?

