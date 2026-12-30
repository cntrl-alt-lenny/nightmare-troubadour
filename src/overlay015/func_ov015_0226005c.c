typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
    int z;
} Vec3;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 31;
    u8 pad4[0x10];
} Ov000Item;

typedef struct {
    u8 pad0[0x1c];
    u32 unk1C_0 : 12;
    u32 unk1C_12 : 1;
    u8 pad20[3];
    u8 unk23;
} Unk022647a0;

typedef struct {
    u8 pad0[0xeb0];
    Ov000Item unkEB0;
    Ov000Item unkEC4;
    Ov000Item unkED8;
    u8 padEEC[0x14];
    Ov000Item unkF00;
    Ov000Item unkF14;
    Ov000Item unkF28;
    u8 padF3C[0x40];
    Unk022647a0 unkF7C[1];
    u8 padFA0[0x4a8];
    int unk1448;
    int unk144C;
    int unk1450;
    int unk1454;
    u8 pad1458[0x34];
    u32 unk148C_0 : 9;
    u32 unk148C_9 : 8;
    u32 unk148C_17 : 15;
    u8 unk1490;
    u8 pad1491[0x44];
    u8 unk14D5;
} Ov015Work;

typedef struct {
    u8 pad0[0x30];
    int unk30;
    int unk34;
} Struct_02094160;

struct SoundEntry;

extern Ov000Item data_ov015_0226b3a8;
extern Ov015Work data_ov015_0226a4a8;
extern Struct_02094160 gSharedState;
extern int func_ov000_021b6458(Ov000Item *self);
extern int func_02006498(void);
extern void Touch_GetPoint(int *x, int *y);
extern int VEC_Distance(Vec3 *a, Vec3 *b);
extern void func_ov015_0226171c(int value);
extern void func_ov000_021b643c(Ov000Item *item);
extern Unk022647a0 *func_ov015_022647a0(Unk022647a0 *entries, int count);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline void Vec3_Set(Vec3 *vec, int x, int y, int z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void func_ov015_0226005c(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int pressed = func_ov000_021b6458(&data_ov015_0226b3a8);

    if (!pressed && work->unkF00.unk0_0 && func_02006498()) {
        int x;
        int y;
        Vec3 point;
        Vec3 target;

        Touch_GetPoint(&x, &y);
        Vec3_Set(&point, work->unk1448 + (x << 12), work->unk144C + (y << 12), 0);
        Vec3_Set(&target, work->unk1450, work->unk1454, 0);
        if (VEC_Distance(&point, &target) < 0x20000) {
            pressed = 1;
        }
    }
    if (pressed) {
        func_ov015_0226171c(3);
        func_ov000_021b643c(&work->unkF00);
        work->unk14D5 = func_ov015_022647a0(work->unkF7C, work->unk1490)->unk23;
        Sound_PlayEffect(0x3a, -1, 0, 1);
    }
    if (func_ov000_021b6458(&work->unkEB0)) {
        func_ov000_021b643c(&work->unkF00);
        work->unk148C_9 = 6;
        gSharedState.unk30 = -1;
        gSharedState.unk34 = 0x32;
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    if (func_ov000_021b6458(&work->unkEC4)) {
        func_ov000_021b643c(&work->unkF14);
        work->unk148C_9 = 6;
        gSharedState.unk30 = -1;
        gSharedState.unk34 = 0x33;
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    if (func_ov000_021b6458(&work->unkED8)) {
        func_ov000_021b643c(&work->unkF28);
        work->unk148C_9 = 6;
        gSharedState.unk30 = -1;
        gSharedState.unk34 = 0x34;
        Sound_PlayEffect(0x3a, -1, 0, 1);
    }
}
