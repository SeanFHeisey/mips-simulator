# MIPS Processor Simulator

A MIPS processor pipeline simulator implementing instruction fetch, decode, execute, memory, and writeback stages.

## Features

- **ALU Operations**: Add, subtract, AND, OR, shift, set-less-than (signed/unsigned)
- **Instruction Types**: R-type, I-type, J-type
- **Memory Access**: Load word (lw), store word (sw) with word alignment validation
- **Branch/Jump**: BEQ, J instructions with proper PC updates
- **Control Unit**: Signal generation for RegWrite, MemRead, MemWrite, ALUSrc, Branch

## Supported Instructions

| Type | Instructions |
|------|--------------|
| R-type | add, and, or, slt, sltu |
| I-type | addi, lw, sw, lui, beq, slti, sltiu |
| J-type | j |

## Architecture

```
┌─────────────┐   ┌─────────────┐   ┌─────────────┐
│   Fetch     │──▶│   Decode    │──▶│   Execute   │
└─────────────┘   └─────────────┘   └─────────────┘
                                           │
┌─────────────┐   ┌─────────────┐          ▼
│  Writeback  │◀──│   Memory    │◀─────────┘
└─────────────┘   └─────────────┘
```

## Build

```bash
gcc -o spimcore project.c spimcore.c
```

## Usage

```bash
./spimcore <input_file>
```