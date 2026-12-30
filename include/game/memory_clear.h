#ifndef GAME_MEMORY_CLEAR_H
#define GAME_MEMORY_CLEAR_H

/*
 * Filling memory with one value. The library's header wraps the three loops in inline functions
 * that keep the value in a volatile local, as Nintendo's older macros for the Game Boy Advance did
 * (`vu32 tmp = data`). That is why the value goes through the stack at 527 of the 529 calls of
 * MIi_CpuClear32 and MIi_CpuClearFast in the European game that were not yet in C when this was found.
 * It belongs here and nowhere else: check_fake_matches.py refuses a volatile local in a source file.
 */
typedef volatile unsigned short MiVolatile16;
typedef volatile unsigned int MiVolatile32;

extern void MIi_CpuClear16(unsigned short value, void *dest, unsigned int size);
extern void MIi_CpuClear32(unsigned int value, void *dest, unsigned int size);
extern void MIi_CpuClearFast(unsigned int value, void *dest, unsigned int size);

static inline void MI_CpuFill16(void *dest, unsigned short value, unsigned int size) {
    MiVolatile16 data = value;
    MIi_CpuClear16(data, dest, size);
}

static inline void MI_CpuFill32(void *dest, unsigned int value, unsigned int size) {
    MiVolatile32 data = value;
    MIi_CpuClear32(data, dest, size);
}

static inline void MI_CpuFillFast(void *dest, unsigned int value, unsigned int size) {
    MiVolatile32 data = value;
    MIi_CpuClearFast(data, dest, size);
}

#define MI_CpuClear16(dest, size) MI_CpuFill16((dest), 0, (size))
#define MI_CpuClear32(dest, size) MI_CpuFill32((dest), 0, (size))
#define MI_CpuClearFast(dest, size) MI_CpuFillFast((dest), 0, (size))

#endif
