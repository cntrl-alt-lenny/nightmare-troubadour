typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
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
    s32 unkc9ec_0 : 16;
    u32 unkc9ec_16 : 4;
    u32 unkc9ec_20 : 12;
    u8 padc9f0[4];
    u32 unkc9f4_0 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 13;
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
extern int func_ov000_021bb808(int id);
extern int func_ov000_021b6bc8(void *list);
extern void func_ov011_0226111c(void);
extern void func_ov011_022615f0(void);
extern void func_ov011_02261690(void);

void func_ov011_02260dc4(void) {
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
            int count;
            int columns;

            if (func_ov011_02261bb8() == 5) {
                func_ov000_021b6ba0(bar);
            }
            if (work->unkc9ea < total - 1) {
                work->unkc9ea++;
            }
            count = func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8 >= 0x28
                ? 0x28
                : func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8;
            columns = count - (func_ov011_02261bb8() - 1) * 8 >= 8
                ? 8
                : count - (func_ov011_02261bb8() - 1) * 8;
            if (work->unkc9ec_0 > columns - 1) {
                work->unkc9ec_0 = columns - 1;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x10) {
            int count;
            int columns;

            count = func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8 >= 0x28
                ? 0x28
                : func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8;
            columns = count - (func_ov011_02261bb8() - 1) * 8 >= 8
                ? 8
                : count - (func_ov011_02261bb8() - 1) * 8;
            work->unkc9ec_0++;
            if (columns == work->unkc9ec_0) {
                work->unkc9ec_0 = 0;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x20) {
            int count;
            int columns;

            count = func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8 >= 0x28
                ? 0x28
                : func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8;
            columns = count - (func_ov011_02261bb8() - 1) * 8 >= 8
                ? 8
                : count - (func_ov011_02261bb8() - 1) * 8;
            if (work->unkc9ec_0 != 0) {
                work->unkc9ec_0--;
            } else {
                work->unkc9ec_0 = columns - 1;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        func_ov011_0226111c();
        if (data_02094c60.unk44 & 1) {
            work->unkc9ec_16 = 3;
            func_ov011_022615f0();
        }
    }
    if (data_02094c60.unk44 & 0x400) {
        func_ov011_02261690();
    }
}
