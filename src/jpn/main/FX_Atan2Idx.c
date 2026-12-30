#include "../game/fixed_math.h"
#include "../game/runtime_math.h"

typedef unsigned short u16;

u16 FX_Atan2Idx(int x, int y) {
    int base, add, n;

    /* Negate in unsigned arithmetic so INT_MIN keeps its bit pattern for the signed comparisons. */
    if (x > 0) {
        if (y > 0) {
            if (y > x) {
                n = x;
                base = 0;
                add = 1;
            } else if (y < x) {
                n = y;
                y = x;
                base = 0x4000;
                add = 0;
            } else {
                return 0x2000;
            }
        } else if (y < 0) {
            y = (int)(0u - (unsigned int)y);
            if (y < x) {
                n = y;
                y = x;
                base = 0x4000;
                add = 1;
            } else if (y > x) {
                n = x;
                base = 0x8000;
                add = 0;
            } else {
                return 0x6000;
            }
        } else {
            return 0x4000;
        }
    } else if (x < 0) {
        x = (int)(0u - (unsigned int)x);
        if (y < 0) {
            y = (int)(0u - (unsigned int)y);
            if (y > x) {
                base = -0x8000;
                n = x;
                add = 1;
            } else if (y < x) {
                n = y;
                y = x;
                base = -0x4000;
                add = 0;
            } else {
                return 0xa000;
            }
        } else if (y > 0) {
            if (y < x) {
                n = y;
                y = x;
                base = -0x4000;
                add = 1;
            } else if (y > x) {
                base = 0;
                n = x;
                add = 0;
            } else {
                return 0xe000;
            }
        } else {
            return 0xc000;
        }
    } else {
        if (y >= 0) {
            return 0;
        }
        return 0x8000;
    }
    if (y == 0) {
        return 0;
    }
    /* A mistake of the game: a ratio just under 1, such as 8191 / 8192, is rounded up to 1.0 and reads
     * entry 128 of a table that ends at 127. gGxTexPlttStartAddrs follows it and begins with 0, so the
     * angle is 45 degrees off. An x or y of INT_MIN can even read in front of the table. */
    if (add) {
        return base + gAtanIndexTable[Fx_Divide(n, y) >> 5];
    }
    return base - gAtanIndexTable[Fx_Divide(n, y) >> 5];
}
