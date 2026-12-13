# TODO

---


```c
My process is:

    Determine the mapper and split the iNES file up into the necessary chunks
        The flip side of this when done, I've got a shell script using printf(1) and hex escapes to generate the iNES header and then cat(1) to stick it all together.

    Determine which of the PRG banks are mapped on RESET according to the mapper, these will 99% of the time correspond with 0x8000-0xBFFF and 0xC000-0xFFFF

    For the 6502, 0xFFFA is your NMI (vblank) vector, 0xFFFC is your RESET (start) vector, and 0xFFFE is your IRQ (DMC, brk, maskable) vector. 6502 is little-endian so you'll have to byteswap.

    If the title has been disassembled before or there is work on a title by the same developer, I tend to take a peek at it to get an idea on how their stuff is organized. For instance, SRD titles like Super Mario Bros. and Doki Doki Panic tend to be broken up into code files for: main entry, player routines, enemy routines, collision crosses, sprite rendering, and then some other odds and ends. This isn't crucial but may help you determine how that developer liked to segregate code, which helps in determining file boundaries and things like that.

    Since the 6502 is 8-bit, misalignment in disassembly corrects pretty quick (vs something like M68000 where a misalignment can domino effect into the next several operations being misidentified). Still, you're going to run into times where a legitimate label exists "between" two parts of a supposed operation because da65(1) got the wrong one, it just goes in order and knows nothing of the actual logical structure of the code. I solved this dilemma succinctly by writing my own, much simpler disassembler called dis65(1) that reads binary data straight off stdin. It's one pass so you don't get any labels or anything like that, but in the event I have like 2 or 3 bytes misaligned somewhere that got butchered by da65(1), I just printf+pipe those into my disassembler to get the couple opcodes I need. I don't know the situation regarding stdin-supporting disassemblers for other targets, but I may work one up for M68000 soon if I don't find one, switched gears to a MegaCD project recently.

    As suggested by the use of mappers, you'll need to be prepared for code to jump to just about anywhere, and identifying where in the particular code you're disassembling the mapper control functions are is crucial, that way, from the outset, you're well aware any time a banking operation is happening because that is going to change your memory map and visible symbols. Less common but also possible is code in CHR, Dragon Quest on CNROM does this. Typically you'll have both the banking operation (to get the right CHR visible to the PPU) and then a separate operation to copy the data out of the PPU. These can be particularly tricky because a CHR bank won't represent one contiguous memory map, rather, it could be multiple independent sections of code that all get loaded to the same memory address for execution. Generally though, CHR banks by definition should be character data, so opening them up in a tile viewer is a quick way to see if you're dealing with data getting copied out of CHR. Anything that is made up of non-character data will be garbled, telling you you may have code/non-character data that gets copied from the PPU address space.

Hopefully those are some helpful pointers. When it comes to actually *producing* something usable, you're certainly going to want to get familiar with cc65's linker script system, as that helps segregate code into separate banks while still keeping one global namespace, very important if you want to directly reference the labels of routines in other banks without some more complicated process of maintaining the correct addresses. My advice is to compare early and often. On all my disassemblies, I am constantly running a diff with a stock ROM as I go, providing any sections I haven't disassembled yet as large incbin blobs, that way the final ROM I produce throughout my process is 1:1, even when I've only disassembled one subroutine. I provide .equ values for the various labels until such time as the code containing that label is disassembled, at which point I remove the .equs so that I can verify with real code the pointer is still exactly the same.

One thing that does trip me up sometimes is, depending on platform, some assemblers will perform optimizations. For instance, ca65(1) will automatically shorten any zeropage references, so if you do an operation that would normally be an absolute address, and you provide just a zero page address, many times it will optimize to the zero page version. You have to, in those circumstances, explicitly request an absolute address. Generally this points to a spot in the code where either the assembler the original developer was using didn't do optimizations at all or the symbol in question wasn't resolved at assembly time so it left an absolute addressing instruction to be filled in with what'll wind up being a zero page address by the linker.

Sorry for the shameless plug too, but take a look at my Dragon Quest disassembly here: https://gitlab.com/segaloco/dq1disasm

I set out with the specific goal of making that as easy for a programmer to pick up and actually work with. Not intending this as criticism, disassembly isn't something someone does at a snap of a finger, but I've come across countless disassemblies out there in the world that are great for making little hacks here and there, but don't present the code the way I'd want code as an actual programmer, with all labels directly resolved, table indices based on direct references to labels in tables, divided by element size, etc. etc. Being that I didn't want to just have this complaint in my mind without ponying up, I started that disassembly to wrap my head around the NES better and figure out, well, how does one make a disassembly ideal for programmers. I'm not going to claim mine is ideal, but that's one of my guiding principles when working on disassembly stuff.

Best of luck, always happy to share ideas over PM too, encouraging disassembly projects is one of my key goals in these sorts of communities, the more code that gets broken open, the more we all benefit.
```



## how to write a disassebler  based on gemini 

---

To build a disassembler that reads a .nes file and outputs clean assembly code that ca65 can re-assemble back into a working ROM, you follow a three-stage pipeline: parse the binary layout, decode the 6502 machine code, and emit ca65-compatible source files.

1. Parse the .nes Container

• Validate the header: Read the first 16 bytes and confirm bytes 0–3 equal 4E 45 53 1A (NES\x1A).
• Calculate section sizes: Read byte 4 for the number of 16 KB PRG banks (prg_size = header[4] * 16384) and byte 5 for the number of 8 KB CHR banks (chr_size = header[5] * 8192).
• Check for a trainer: Check bit 2 of byte 6 (header[6] & 0x04); if set, skip an extra 512 bytes right after the 16-byte header before reading PRG.
• Extract raw slices: Slice prg_data from the file, and save the remaining chr_data directly to a separate file (such as chr.bin) so ca65 can re-include it later without trying to disassemble pixel tiles as code.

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

