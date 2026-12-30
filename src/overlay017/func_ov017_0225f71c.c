typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 1;
    u32 unk0_2 : 1;
    u32 unk0_3 : 29;
    u8 pad4[0x10];
} Ov000Item;

typedef struct {
    char pad0[0x28];
    char *unk28;
    char pad2c[8];
} TextState;

typedef struct {
    char *unk0;
    u8 unk4;
} Entry;

typedef struct {
    char pad0[0x12c];
    Ov000Item unk12c;
    char pad140[0x11c];
    Entry unk25c[40];
    char pad39c[4];
    TextState unk3a0;
    char pad3d4[4];
    TextState unk3d8;
    TextState unk40c;
    TextState unk440;
    u32 unk474_0 : 1;
    u32 unk474_1 : 16;
    u32 unk474_17 : 15;
    u16 unk478;
    u8 unk47a;
    u8 unk47b;
    u32 unk47c_0 : 8;
    u32 unk47c_8 : 8;
    u32 unk47c_16 : 1;
    u32 unk47c_17 : 15;
    u8 unk480;
} Struct_ov017_02260770;

struct SoundEntry;

extern Struct_ov017_02260770 data_ov017_02260770;
extern char data_ov017_0226097c[];

extern int func_ov017_0225ed18(void);
extern int func_ov000_021b6bc8(void *);
extern void func_ov017_0225fc2c(int flags);
extern void func_ov017_0225f9b0(int flags, int first, int selected, int keep);
extern char *func_ov000_021b6458(Ov000Item *self);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov017_0225f71c(int force) {
    Struct_ov017_02260770 *state = &data_ov017_02260770;
    int row = func_ov017_0225ed18();
    int first = func_ov000_021b6bc8(data_ov017_0226097c);
    int scrolled = 0;
    int moved = 0;

    if (state->unk47a != first) {
        state->unk47a = first;
        scrolled = 1;
    }
    if (row != 0) {
        if (row <= (int)state->unk47c_8) {
            state->unk47b = row;
            state->unk474_1 = state->unk47b - 1 + first;
            state->unk478 = state->unk474_1;
        }
        state->unk480 = 0;
    }
    if (state->unk478 != state->unk474_1) {
        state->unk478 = state->unk474_1;
        moved = 1;
        state->unk47c_16 = 0;
    }
    if (state->unk474_1 < first ||
        state->unk474_1 > first + (state->unk47c_8 < 6 ? state->unk47c_8 : 6) - 1 ||
        state->unk47c_8 == 0) {
        state->unk47b = 0;
    } else {
        state->unk47b = state->unk474_1 - first + 1;
    }
    if (scrolled || force) {
        func_ov017_0225fc2c(0xc);
        if (state->unk47b != 0 || scrolled) {
            func_ov017_0225f9b0(0xc, first, state->unk474_1 + 1, 0);
        }
    } else if (func_ov000_021b6458(&state->unk12c)) {
        func_ov017_0225fc2c(2);
        if (state->unk47b != 0) {
            func_ov017_0225f9b0(2, first, state->unk474_1 + 1, 1);
        }
        state->unk12c.unk0_2 = 0;
        Sound_PlayEffect(0x35, -1, 0, 1);
    }
    if ((state->unk474_1 != state->unk47c_0 && state->unk47b != 0 && row != 0) || force || moved) {
        state->unk47c_16 = 0;
        state->unk47c_0 = state->unk474_1;
        func_ov017_0225fc2c(3);
        if (state->unk47b != 0) {
            func_ov017_0225f9b0(3, first, state->unk474_1 + 1, 0);
        }
        Sound_PlayEffect(0x4c, -1, 0, 1);
    }
}
