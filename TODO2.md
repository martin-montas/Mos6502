asking what to do about not knowing labels initially


--- 
For your NES disassembler, you're describing a common problem: **forward references**.

A label can be referenced before its definition appears in the assembly file.

For example:

```asm
    JMP START

    LDA #$10
    STA $00

START:
    LDX #$FF
    TXS
```

When your disassembler encounters `JMP START`, it hasn't encountered the `START` label yet.

There are a few ways to handle this.

## **1. Two-pass disassembly (recommended)**

This is the approach I'd recommend for your project.

Instead of trying to identify labels and print instructions simultaneously, separate the process into two passes.

**Pass 1: Discover addresses**

1. Disassemble instructions.
2. Identify branch destinations (`BEQ`, `BNE`, etc.).
3. Identify jump destinations (`JMP`, `JSR`).
4. Store those destination addresses as potential labels.

**Pass 2: Generate output**

1. Disassemble the instructions again.
2. Check whether the current address has a label.
3. Print the label before the instruction.
4. Replace matching operands with label names.

For example, suppose your program contains:

```asm
$C000: JMP $C010
$C003: LDA #$10
$C005: STA $00
$C010: LDX #$FF
```

Pass 1 discovers `$C010` as a jump destination.

Pass 2 produces:

```asm
    JMP L_C010

    LDA #$10
    STA $00

L_C010:
    LDX #$FF
```

## **2. What addresses should become labels?**

I'd initially consider these instructions:

| Instruction  | Address to track                              |
| ------------ | --------------------------------------------- |
| JMP absolute | Jump destination                              |
| JMP indirect | Pointer address (not necessarily destination) |
| JSR          | Subroutine destination                        |
| BEQ          | Branch destination                            |
| BNE          | Branch destination                            |
| BCC          | Branch destination                            |
| BCS          | Branch destination                            |
| BMI          | Branch destination                            |
| BPL          | Branch destination                            |
| BVC          | Branch destination                            |
| BVS          | Branch destination                            |

One important distinction: `JMP ($1234)` does not tell your disassembler the actual jump destination. It only identifies the pointer location `$1234`. Don't automatically treat that pointer location as a code label.

## **3. Use a data structure to store labels**

Conceptually, you could maintain a collection of discovered addresses.

For example:

| Address | Label    | Reference type |
| ------- | -------- | -------------- |
| `$C010` | `L_C010` | JMP            |
| `$C020` | `L_C020` | JSR            |
| `$C035` | `L_C035` | BEQ            |

You can then look up an address when generating the final disassembly.

**My recommendation:** Implement a two-pass disassembler. It will make forward references, backward references, branch labels, and subroutine labels much easier to manage.

One additional consideration for your NES disassembler: distinguish between addresses that are valid PRG ROM instruction locations and addresses that point to RAM, registers, or data. Not every address referenced by an instruction should become a code label.
