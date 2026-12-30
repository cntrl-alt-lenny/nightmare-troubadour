typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[8];
    u16 value;
    u16 total;
    u8 page;
} Ov000Curve;

typedef struct {
    u8 pad0[0x12c];
    u32 unk12c;
    u8 pad130[0x344];
    u32 unk474_0 : 1;
    u32 unk474_1 : 16;
    u32 unk474_17 : 15;
    u8 pad478[3];
    u8 unk47b;
    u32 unk47c_0 : 8;
    u32 unk47c_8 : 8;
    u32 unk47c_16 : 1;
    u32 unk47c_17 : 15;
    u8 unk480;
} Struct_ov017_02260770;

typedef struct {
    u8 pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

struct SoundEntry;

extern Struct_ov017_02260770 data_ov017_02260770;
extern Ov000Curve data_ov017_0226097c;
extern Unk02094c60 data_02094c60;

extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void func_ov000_021b6b8c(Ov000Curve *bar);
extern void func_ov000_021b6ba0(Ov000Curve *bar);
extern void func_ov000_021b6b54(Ov000Curve *bar);
extern void func_ov000_021b6b34(Ov000Curve *bar);
extern int func_ov000_021b6bc8(void *bar);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov017_0225ea14(void) {
    Struct_ov017_02260770 *state = &data_ov017_02260770;
    Ov000Curve *bar = &data_ov017_0226097c;
    int row = state->unk47b;

    if (state->unk47c_8 == 0) {
        return;
    }
    if (Touch_IsHeld()) {
        return;
    }
    if (func_02006590()) {
        return;
    }
    if (data_02094c60.unk46 & 0xf0) {
        if (data_02094c60.unk46 & 0x40) {
            if (state->unk474_1 != 0) {
                if (row == 1) {
                    func_ov000_021b6b8c(bar);
                }
                state->unk474_1--;
                state->unk480 = 0;
                Sound_PlayEffect(0x4c, -1, 0, 1);
            }
        } else if (data_02094c60.unk46 & 0x80) {
            if (state->unk474_1 < state->unk47c_8 - 1) {
                if (row == (state->unk47c_8 >= 6 ? 6 : state->unk47c_8)) {
                    func_ov000_021b6ba0(bar);
                }
                state->unk474_1++;
                state->unk480 = 0;
                Sound_PlayEffect(0x4c, -1, 0, 1);
            }
        } else if (data_02094c60.unk46 & 0x10) {
            state->unk474_1 += 6;
            if (state->unk474_1 > state->unk47c_8 - 1) {
                state->unk474_1 = state->unk47c_8 - 1;
            }
            func_ov000_021b6b54(bar);
            state->unk480 = 0;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x20) {
            if (state->unk474_1 < 6) {
                state->unk474_1 = 0;
            } else {
                state->unk474_1 -= 6;
            }
            func_ov000_021b6b34(bar);
            state->unk480 = 0;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        if (state->unk474_1 < func_ov000_021b6bc8(bar)) {
            state->unk474_1 = func_ov000_021b6bc8(bar);
        }
        if (state->unk474_1 >= func_ov000_021b6bc8(bar) + 6) {
            state->unk474_1 = func_ov000_021b6bc8(bar) + 5;
        }
    } else if (state->unk47c_16) {
        if (data_02094c60.unk44 & 0x300) {
            state->unk12c |= 4;
        }
    }
}
