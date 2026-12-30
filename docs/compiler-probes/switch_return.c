/* func_ov000_021b7f04, Ov000_WriteWindowMode: `return` in each case. With `break` 1.2 runs the last case under
 * conditions, `ldreq`, `biceq`, instead of branching to it. */
typedef volatile unsigned int vu32;
#define DISPCNT (*(vu32 *)0x04000000)
#define DB_DISPCNT (*(vu32 *)0x04001000)
#ifndef OTHER
#define LEAVE return
#else
#define LEAVE break
#endif

void func_ov000_021b7f04(int screen, int mode) {
    switch (screen) {
    case 0:
        DISPCNT = (DISPCNT & ~0xe000) | (mode << 13);
        LEAVE;
    case 1:
        DB_DISPCNT = (DB_DISPCNT & ~0xe000) | (mode << 13);
        LEAVE;
    }
}
