#ifndef BITOPS_H
#define BITOPS_H

#include <stdio.h>
#include <stdint.h>

/* Phase 1: Bit manipulation primitives (32-bit helpers + 64-bit views) */
unsigned int SetBit(unsigned int value, int position);
unsigned int ClearBit(unsigned int value, int position);
unsigned int ToggleBit(unsigned int value, int position);
int GetBit(unsigned int value, int position);
int CountBits(unsigned int value);
unsigned int ShiftLeft(unsigned int value, int positions);
unsigned int ShiftRight(unsigned int value, int positions);
void PrintBinary(unsigned int value);
void PrintHex(unsigned int value);

/* 64-bit popcount helper */
static inline int popcount64(uint64_t x) {
    int c = 0;
    while (x) { x &= (x - 1); ++c; }
    return c;
}

#endif /* BITOPS_H */
