# info about unsupported instructions from AI

---




Your table already covers the **151 official 6502 opcodes** very well. What's missing is support for the undocumented (unofficial) opcodes used by the NES's Ricoh 2A03 CPU.

There are 256 possible opcode values, so you'll want to account for all of them if your goal is a complete disassembler.

I recommend separating unofficial opcodes into three categories:

1. Unofficial NOPs — relatively easy to support.
2. Unofficial functional instructions — instructions that perform actual operations.
3. Unstable or hardware-dependent instructions — instructions whose behavior is less predictable.

## **1. Unofficial NOP instructions**

These are the easiest to add. They don't perform meaningful operations, but their instruction lengths matter enormously to your disassembler.

| Opcode | Addressing mode | Bytes |
| ------ | --------------- | ----- |
| `$1A`  | Implied         | 1     |
| `$3A`  | Implied         | 1     |
| `$5A`  | Implied         | 1     |
| `$7A`  | Implied         | 1     |
| `$DA`  | Implied         | 1     |
| `$FA`  | Implied         | 1     |
| `$80`  | Immediate       | 2     |
| `$82`  | Immediate       | 2     |
| `$89`  | Immediate       | 2     |
| `$C2`  | Immediate       | 2     |
| `$E2`  | Immediate       | 2     |
| `$04`  | Zero page       | 2     |
| `$44`  | Zero page       | 2     |
| `$64`  | Zero page       | 2     |
| `$14`  | Zero page,X     | 2     |
| `$34`  | Zero page,X     | 2     |
| `$54`  | Zero page,X     | 2     |
| `$74`  | Zero page,X     | 2     |
| `$D4`  | Zero page,X     | 2     |
| `$F4`  | Zero page,X     | 2     |
| `$0C`  | Absolute        | 3     |
| `$1C`  | Absolute,X      | 3     |
| `$3C`  | Absolute,X      | 3     |
| `$5C`  | Absolute,X      | 3     |
| `$7C`  | Absolute,X      | 3     |
| `$DC`  | Absolute,X      | 3     |
| `$FC`  | Absolute,X      | 3     |

For your disassembler, these can all be represented as `NOP`, provided you preserve their correct addressing modes and lengths.

## **2. Unofficial functional instructions**

These actually perform operations. They're worth recognizing because a recursive-descent disassembler needs to know their lengths and operands.

| Mnemonic | Opcodes                       | Operation     |
| -------- | ----------------------------- | ------------- |
| SLO      | `$03,$07,$0F,$13,$17,$1B,$1F` | ASL then ORA  |
| RLA      | `$23,$27,$2F,$33,$37,$3B,$3F` | ROL then AND  |
| SRE      | `$43,$47,$4F,$53,$57,$5B,$5F` | LSR then EOR  |
| RRA      | `$63,$67,$6F,$73,$77,$7B,$7F` | ROR then ADC  |
| SAX      | `$83,$87,$8F,$97`             | Store A AND X |
| LAX      | `$A3,$A7,$AF,$B3,$B7,$BF`     | Load A and X  |
| DCP      | `$C3,$C7,$CF,$D3,$D7,$DB,$DF` | DEC then CMP  |
| ISC      | `$E3,$E7,$EF,$F3,$F7,$FB,$FF` | INC then SBC  |

These are generally considered stable unofficial instructions. Their behavior and addressing modes are documented in the [NESdev unofficial opcode reference](https://www.nesdev.org/wiki/CPU_unofficial_opcodes?utm_source=chatgpt.com).

There are also several individual instructions:

| Opcode | Mnemonic | Addressing mode |
| ------ | -------- | --------------- |
| `$0B`  | ANC      | Immediate       |
| `$2B`  | ANC      | Immediate       |
| `$4B`  | ALR      | Immediate       |
| `$6B`  | ARR      | Immediate       |
| `$CB`  | AXS      | Immediate       |
| `$EB`  | SBC      | Immediate       |

One interesting detail: `$EB` is an unofficial duplicate of the official immediate SBC instruction `$E9`.

## **3. KIL/JAM instructions**

These halt the CPU until reset.

| Opcodes | Mnemonic | Bytes |
| ------- | -------- | ----- |
| `$02`   | KIL      | 1     |
| `$12`   | KIL      | 1     |
| `$22`   | KIL      | 1     |
| `$32`   | KIL      | 1     |
| `$42`   | KIL      | 1     |
| `$52`   | KIL      | 1     |
| `$62`   | KIL      | 1     |
| `$72`   | KIL      | 1     |
| `$92`   | KIL      | 1     |
| `$B2`   | KIL      | 1     |
| `$D2`   | KIL      | 1     |
| `$F2`   | KIL      | 1     |

For disassembly purposes, recognize them as one-byte instructions. You don't need to reproduce their CPU-halting behavior.

## **4. Unstable unofficial instructions**

These are less predictable and are generally not recommended for normal NES programming.

| Opcode | Mnemonic  | Addressing mode |
| ------ | --------- | --------------- |
| `$8B`  | XAA       | Immediate       |
| `$AB`  | LAX / LXA | Immediate       |
| `$93`  | AHX       | Indirect,Y      |
| `$9F`  | AHX       | Absolute,Y      |
| `$9B`  | TAS       | Absolute,Y      |
| `$9C`  | SHY       | Absolute,X      |
| `$9E`  | SHX       | Absolute,Y      |
| `$BB`  | LAS       | Absolute,Y      |

You should still recognize these in your disassembler. Just distinguish them from stable instructions.

## **5. A few issues I noticed in your existing table**

There are three cycle-count corrections I'd make:

**A. EOR&#x20;**`$41`

You currently have:

```cpp
{0x41, "EOR", INDIN, 6, 1},
```

It should have no page-crossing penalty:

```cpp
{0x41, "EOR", INDIN, 6, 0},
```

**B. STA absolute indexed**

Your `$9D` and `$99` entries should have 5 cycles unconditionally, not 4 cycles plus a page-crossing penalty.

**C. STA indirect indexed**

Your `$91` entry should have 6 cycles unconditionally, not 5 plus a page-crossing penalty.

Stores have fixed cycle counts in these addressing modes, unlike indexed reads.

## **6. How I'd organize your opcode table**

Since you're building a disassembler, I'd recommend:

- Support all 151 official opcodes.
- Support all stable unofficial opcodes.
- Recognize KIL/JAM instructions.
- Recognize unstable instructions, even if you annotate them as undocumented or unstable.
- Reserve a fallback for any unrecognized or unsupported entry.

One important distinction: your table's cycle-count field is not the instruction length. Keep instruction length separately, or derive it from the addressing mode.

For example, an absolute-address instruction occupies 3 bytes, even if it takes 4, 5, or 6 CPU cycles.

**Useful reference:** [NESdev — Complete unofficial opcode reference](https://www.nesdev.org/wiki/CPU_unofficial_opcodes?utm_source=chatgpt.com). It includes the full 256-opcode matrix, addressing modes, and cycle information.

My recommendation is to aim for a complete 256-entry opcode table rather than gradually adding opcodes whenever you encounter them in a ROM. That will make your disassembler substantially more reliable.
