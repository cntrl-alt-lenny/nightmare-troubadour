#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct {
    u32 start;
    u32 end;
} VramRange;

typedef struct {
    char pad0[0x1914];
    u32 rangeCount;
    VramRange ranges[3];
    VramRange paletteRange;
    VramRange compressedRange;
    char pad1940[0x1808];
} TextureVram;

/* The same state from 0x1000 on. */
typedef struct {
    char pad0[0x914];
    u32 rangeCount;
} TextureVramLists;

extern TextureVram gTextureVram;
extern TextureVramLists data_02184128;
extern void GX_SetBankForTex(int banks);
extern void GX_SetBankForTexPltt(int banks);

int func_02010240(int textureBanks, int paletteBanks, u32 compressedEnd, u32 compressedStart,
    u32 paletteStart) {
    TextureVram *state = &gTextureVram;

    GX_SetBankForTex(textureBanks);
    GX_SetBankForTexPltt(paletteBanks);
    MI_CpuClear32(state, sizeof(*state));
    data_02184128.rangeCount = 1;
    switch (textureBanks) {
    case 0:
        state->ranges[0].end = 0;
        break;
    case 1:
    case 2:
    case 4:
    case 8:
        state->ranges[0].end = 0x20000;
        break;
    case 3:
    case 5:
    case 6:
    case 9:
    case 10:
    case 12:
        state->ranges[0].end = 0x40000;
        break;
    case 7:
    case 11:
    case 13:
    case 14:
        state->ranges[0].end = 0x60000;
        break;
    case 15:
        state->ranges[0].end = 0x80000;
        break;
    }
    switch (paletteBanks) {
    case 0:
        state->paletteRange.end = 0;
        break;
    case 0x20:
    case 0x40:
        state->paletteRange.end = 0x4000;
        break;
    case 0x60:
        state->paletteRange.end = 0x8000;
        break;
    case 0x10:
        state->paletteRange.end = 0x10000;
        break;
    case 0x30:
        state->paletteRange.end = 0x14000;
        break;
    case 0x70:
        state->paletteRange.end = 0x18000;
        break;
    }
    state->paletteRange.start = paletteStart;
    if (compressedEnd != 0) {
        if (state->ranges[0].end < 0x40000) {
            return 0;
        }
        state->rangeCount = 2;
        if (state->ranges[0].end == 0x40000) {
            state->compressedRange.start = compressedStart;
            state->compressedRange.end = compressedEnd;
            state->ranges[0].start = state->compressedRange.end;
            state->ranges[0].end = 0x20000;
            state->ranges[1].start = 0x20000 + (compressedEnd >> 1);
            state->ranges[1].end = 0x40000;
        } else if (state->ranges[0].end == 0x60000 || state->ranges[0].end == 0x80000) {
            u32 end = 0x60000;

            if (state->ranges[0].end == 0x80000) {
                end = 0x80000;
            }
            state->compressedRange.start = compressedStart;
            state->compressedRange.end = compressedEnd;
            state->ranges[0].start = state->compressedRange.end;
            state->ranges[0].end = 0x20000;
            state->ranges[1].start = 0x20000 + (compressedEnd >> 1);
            state->ranges[1].end = end;
        } else {
            return 0;
        }
    }
    return 1;
}
