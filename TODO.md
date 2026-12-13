# TODO

---

You calculate the CPU address whenever you need to know where an instruction resides in the 6502's memory space.

You don't need to calculate it every time you access the binary.

I'd recommend calculating it **once at the beginning of each disassembly-loop iteration**.

## **1. At the beginning of your loop**

```
while (pc < file_size) {

    uint16_t instruction_pc = load_address + pc;

    uint8_t opcode = buffer[pc];

    // Decode instruction...
}
```

Now you have two variables:

- `pc`: file offset.
- `instruction_pc`: CPU address.

## **2. Where you use instruction_pc**

There are four important situations.

**A. Printing instruction addresses**

Instead of:

```
printf("%04X:", pc);
```

Use:

```
printf("%04X:", instruction_pc);
```

**B. Generating labels**

When checking whether the current instruction needs a label:

```
if (arrayContains(&a, instruction_pc)) {
    printf("label_%04X:\n", instruction_pc);
}
```

**C. Calculating relative branches**

For `BEQ`, `BNE`, `BCC`, etc.:

```
int8_t offset = (int8_t)buffer[pc + 1];

uint16_t destination = instruction_pc + 2 + offset;
```

Remember that the branch offset is relative to the address following the branch instruction.

**D. Tracking jump destinations**

For `JMP` and `JSR`, use the decoded operand directly:

```
uint16_t destination = val16;
insertArray(&a, destination);
```

Don't add `load_address` here.

## **3. Where you should NOT use instruction_pc**

Continue using `pc` for accessing the binary:

```
uint8_t opcode = buffer[pc];
uint8_t lsb = buffer[pc + 1];
uint8_t msb = buffer[pc + 2];
```

And continue advancing it normally:

```
pc += instruction_size;
```

## **4. Quick reference**

| Operation                              | Variable           |
| -------------------------------------- | ------------------ |
| Read binary                            | `pc`               |
| Read operands                          | `pc + 1`, `pc + 2` |
| Advance binary position                | `pc`               |
| Display instruction address            | `instruction_pc`   |
| Calculate branch destination           | `instruction_pc`   |
| Resolve JMP/JSR destination            | `val16`            |
| Compare current address against labels | `instruction_pc`   |

**My recommendation:** Make `instruction_pc` the first thing you calculate inside your disassembly loop. That way, every addressing-mode implementation can access the CPU address without having to recalculate it independently.
