#include "spimcore.h"
/* I have not used C language code obtained from other students, the
Internet, and any other unauthorized sources, either modified or
unmodified. If any code in my program was obtained from an authorized
source, such as textbook or course notes, that has been clearly noted
as a citation in the comments of the program. */
// <Sean Heisey>
// <seanheisey@Knights.ucf.edu>
// Sean Heisey
// CDA 3103
// 4/8/2023
// Course Project
/* ALU */
/* 10 Points */
void ALU(unsigned A,unsigned B,char ALUControl,unsigned *ALUresult,char *Zero)
{
// calculates if a and b are equal
if((A-B)==0)
*Zero = 1;
else
*Zero = 0;
// calculates ALU
switch(ALUControl){
// addition
case 0x0:
*ALUresult = A + B;
break;
// subtraction
case 0x1:
*ALUresult = A - B;
break;
// set less than signed
case 0x2:
if((int)A<(int)B)
*ALUresult = 1;
else
*ALUresult = 0;
break;
// set less than unsigned
case 0x3:
if(A<B)
*ALUresult = 1;
else
*ALUresult = 0;
break;
// bitwise operators
// and
case 0x4:
*ALUresult = A & B;
break;
// or
case 0x5:
*ALUresult = A | B;
break;
// shift left
case 0x6:
*ALUresult = B << 16;
break;
// not
case 0x7:
*ALUresult = ~A;
}
}
/* Instruction Fetch */
/* 10 Points */
int instruction_fetch(unsigned PC,unsigned *Mem,unsigned *instruction)
{
// check if word is aligned
if(PC%4==0)
// gets instruction from memory and shifts right by 2
*instruction = Mem[PC>>2];
else
return 1;
return 0;
}
/* Instruction Partition */
/* 10 Points */
void instruction_partition(unsigned instruction, unsigned *op, unsigned
*r1,unsigned *r2, unsigned *r3, unsigned *funct, unsigned *offset, unsigned *jsec)
{
// shifts right 26
*op = (instruction & 0xfc000000) >> 26,
// shifts right 21 and extracts first 5 bits
*r1 = (instruction & 0x03e00000) >> 21,
// shifts right 16 and extracts first 5 bits
*r2 = (instruction & 0x001f0000) >> 16,
// shifts right 11 and extracts first 5 bits
*r3 = (instruction & 0x0000f800) >> 11,
// extracts first 6 bits
*funct = (instruction & 0x0000003f),
// extracts first 16 bits
*offset = (instruction & 0x0000ffff),
// extracts first 26 bits
*jsec = (instruction & 0x03ffffff);
}
/* Instruction Decode */
/* 15 Points */
int instruction_decode(unsigned op,struct_controls *controls)
{
switch(op){
// add, sub, and, or, slt, or sltu
case 0x0:
*controls = (struct_controls) {1, 0, 0, 0, 0, 7, 0, 0, 1};
break;
// addi
case 0x8:
*controls = (struct_controls) {0, 0, 0, 0, 0, 0, 0, 1, 1};
break;
// lw
case 0x23:
*controls = (struct_controls) {0, 0, 0, 1, 1, 0, 0, 1, 1};
break;
// sw
case 0x2b:
*controls = (struct_controls) {0, 0, 0, 0, 0, 0, 1, 1, 0};
break;
// lui
case 0xf:
*controls = (struct_controls) {0, 0, 0, 0, 0, 6, 0, 1, 1};
break;
// beq
case 0x4:
*controls = (struct_controls) {2, 0, 1, 0, 2, 1, 0, 2, 0};
break;
// slti
case 0xa:
*controls = (struct_controls) {0, 0, 0, 0, 0, 2, 0, 1, 1};
break;
// sltiu
case 0xb:
*controls = (struct_controls) {0, 0, 0, 0, 0, 3, 0, 1, 1};
break;
// j
case 0x2:
*controls = (struct_controls) {0, 0, 0, 0, 0, 0, 0, 0, 0};
break;
default:
return 1;
}
return 0;
}
/* Read Register */
/* 5 Points */
void read_register(unsigned r1,unsigned r2,unsigned *Reg,unsigned *data1,unsigned
*data2)
{
// reads register
*data1 = Reg[r1],
*data2 = Reg[r2];
}
/* Sign Extend */
/* 10 Points */
void sign_extend(unsigned offset,unsigned *extended_value)
{
// calculates sign of bit for positive or negative
if((offset>>15)==1)
// positive
*extended_value = offset | 0xffff0000;
else
// negative
*extended_value = offset & 0x0000ffff;
}
/* ALU Operations */
/* 10 Points */
int ALU_operations(unsigned data1,unsigned data2,unsigned extended_value,unsigned
funct,char ALUOp,char ALUSrc,unsigned *ALUresult,char *Zero)
{
unsigned char ALUcontrol = ALUOp;
switch(ALUOp){
// addition
case 0x0:
// subtraction
case 0x1:
// set less than signed
case 0x2:
// set less than unsigned
case 0x3:
// and
case 0x4:
// or
case 0x5:
// shift left
case 0x6:
break;
// r-type instructions
case 0x7:
switch(funct){
// add
case 0x20:
ALUcontrol = 0x0;
break;
// and
case 0x24:
ALUcontrol = 0x4;
break;
// or
case 0x25:
ALUcontrol = 0x5;
break;
// set less than signed
case 0x2a:
ALUcontrol = 0x2;
break;
// set less than unsigned
case 0x2b:
ALUcontrol = 0x3;
break;
default:
return 1;
}
break;
default:
return 1;
}
// call ALU
if(ALUSrc==1)
ALUSrc = extended_value;
else
ALUSrc = data2;
ALU(data1, ALUSrc, ALUcontrol, ALUresult, Zero);
return 0;
}
/* Read / Write Memory */
/* 10 Points */
int rw_memory(unsigned ALUresult,unsigned data2,char MemWrite,char MemRead,unsigned
*memdata,unsigned *Mem)
{
if(MemRead==1){
// checks address
if((ALUresult%4==0)&&(ALUresult<65536))
// shifts right by 2
*memdata = Mem[ALUresult>>2];
else
return 1;
}
if(MemWrite==1){
// checks address
if((ALUresult%4==0)&&(ALUresult<65536))
// shifts right by 2
Mem[ALUresult>>2] = data2;
else
return 1;
}
return 0;
}
/* Write Register */
/* 10 Points */
void write_register(unsigned r2,unsigned r3,unsigned memdata,unsigned
ALUresult,char RegWrite,char RegDst,char MemtoReg,unsigned *Reg)
{
// calculates register
if(RegWrite==1){
// memory info
if(MemtoReg==1){
// I-type
Reg[r2] = memdata;
// register info
}else if(MemtoReg==0){
if(RegDst==1)
// R-type
Reg[r3] = ALUresult;
else
// I-type
Reg[r2] = ALUresult;
}
}
}
/* PC Update */
/* 10 Points */
void PC_update(unsigned jsec,unsigned extended_value,char Branch,char Jump,char
Zero,unsigned *PC)
{
// add to PC
*PC += 4;
// calculate PC based on branch
if((Zero==1)&&(Branch==1))
*PC = *PC + (extended_value << 2);
// calculate PC based on jump
if(Jump==1)
*PC = (*PC & 0xf0000000) | (jsec << 2);
}
/* I have not used C language code obtained from other students, the
Internet, and any other unauthorized sources, either modified or
unmodified. If any code in my program was obtained from an authorized
source, such as textbook or course notes, that has been clearly noted
as a citation in the comments of the program. */
// <Sean Heisey>
// <seanheisey@Knights.ucf.edu>