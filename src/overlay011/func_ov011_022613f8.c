typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[8];
    u16 value;
    u16 total;
    u8 page;
} Ov000Curve;

typedef struct {
    u8 pad0[0xc9ea];
    s16 unkc9ea;
    u32 unkc9ec_0 : 16;
    u32 unkc9ec_16 : 4;
    u32 unkc9ec_20 : 12;
} Ov011_0226d06c;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

struct SoundEntry;

extern Ov000Curve data_ov011_02279324;
extern Ov011_0226d06c data_ov011_0226d06c;
extern Unk02094c60 data_02094c60;

extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern int Ov000_IsFadeOver(void);
extern int func_ov011_02261bb8(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_ov000_021b6b8c(Ov000Curve *bar);
extern void func_ov000_021b6ba0(Ov000Curve *bar);
extern void func_ov000_021b6b54(Ov000Curve *bar);
extern void func_ov000_021b6b34(Ov000Curve *bar);
extern void func_ov011_0226173c(void);
extern void func_ov011_022615f0(void);
extern void func_ov011_02261690(void);

void func_ov011_022613f8(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Ov000Curve *bar = &data_ov011_02279324;
    int total = bar->total;

    if (Touch_IsHeld()) {
        return;
    }
    if (func_02006590()) {
        return;
    }
    if (!Ov000_IsFadeOver()) {
        return;
    }
    if (total != 0 && (data_02094c60.unk46 & 0x2fff)) {
        if (data_02094c60.unk46 & 0x40) {
            if (func_ov011_02261bb8() == 1) {
                func_ov000_021b6b8c(bar);
            }
            if (work->unkc9ea != 0) {
                work->unkc9ea--;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x80) {
            int last = total < 4 ? total : 4;

            if (last == func_ov011_02261bb8()) {
                func_ov000_021b6ba0(bar);
            }
            if (work->unkc9ea < total - 1) {
                work->unkc9ea++;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x10) {
            work->unkc9ea += 4;
            if (work->unkc9ea > total - 1) {
                work->unkc9ea = total - 1;
            }
            func_ov000_021b6b54(bar);
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x20) {
            if (work->unkc9ea >= 4) {
                work->unkc9ea -= 4;
            } else {
                work->unkc9ea = 0;
            }
            func_ov000_021b6b34(bar);
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        func_ov011_0226173c();
        if (data_02094c60.unk44 & 1) {
            work->unkc9ec_16 = 1;
            func_ov011_022615f0();
        }
    }
    if (data_02094c60.unk44 & 0x400) {
        func_ov011_02261690();
    }
}
