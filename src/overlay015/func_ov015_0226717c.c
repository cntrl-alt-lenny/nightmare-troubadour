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
    u8 pad0[0xbc4];
    u32 unkBC4_0 : 17;
    u32 unkBC4_17 : 8;
    u32 unkBC4_25 : 7;
    u8 unkBC8;
    u8 unkBC9;
    u8 unkBCA;
    u8 unkBCB;
    u32 unkBCC_0 : 8;
    u32 unkBCC_8 : 1;
    u32 unkBCC_9 : 8;
    u32 unkBCC_17 : 8;
    u32 unkBCC_25 : 7;
} Unk0226ba90;

typedef struct {
    u8 pad0[0x46];
    u16 unk46;
} Unk02094c60;

struct SoundEntry;

extern Unk0226ba90 data_ov015_0226ba90;
extern Ov000Curve data_ov015_0226bf10;
extern Unk02094c60 data_02094c60;

extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void func_ov000_021b6b8c(Ov000Curve *bar);
extern void func_ov000_021b6ba0(Ov000Curve *bar);
extern void func_ov000_021b6b54(Ov000Curve *bar);
extern void func_ov000_021b6b34(Ov000Curve *bar);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov015_0226717c(void) {
    Unk0226ba90 *work = &data_ov015_0226ba90;
    Ov000Curve *bar = &data_ov015_0226bf10;
    int row = work->unkBCA;

    if (work->unkBCC_9 != 1) {
        return;
    }
    if (Touch_IsHeld()) {
        return;
    }
    if (func_02006590()) {
        return;
    }
    if (data_02094c60.unk46 & 0x40) {
        if (row == 1) {
            func_ov000_021b6b8c(bar);
        }
        if (work->unkBC4_17 != 0) {
            work->unkBC4_17--;
        }
        work->unkBCC_17 = 0;
        Sound_PlayEffect(0x4c, -1, 0, 1);
    } else if (data_02094c60.unk46 & 0x80) {
        if (row == (work->unkBCC_0 < 6 ? work->unkBCC_0 : 6)) {
            func_ov000_021b6ba0(bar);
        }
        if (work->unkBC4_17 < work->unkBCC_0 - 1) {
            work->unkBC4_17++;
        }
        work->unkBCC_17 = 0;
        Sound_PlayEffect(0x4c, -1, 0, 1);
    } else if (data_02094c60.unk46 & 0x10) {
        work->unkBC4_17 += 6;
        if (work->unkBC4_17 > work->unkBCC_0 - 1) {
            work->unkBC4_17 = work->unkBCC_0 - 1;
        }
        func_ov000_021b6b54(bar);
        work->unkBCC_17 = 0;
        Sound_PlayEffect(0x4c, -1, 0, 1);
    } else if (data_02094c60.unk46 & 0x20) {
        if (work->unkBC4_17 < 6) {
            work->unkBC4_17 = 0;
        } else {
            work->unkBC4_17 -= 6;
        }
        func_ov000_021b6b34(bar);
        work->unkBCC_17 = 0;
        Sound_PlayEffect(0x4c, -1, 0, 1);
    }
}
