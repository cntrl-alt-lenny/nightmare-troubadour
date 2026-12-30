typedef unsigned short u16;
typedef unsigned int u32;

struct SoundEntry;

typedef struct {
    int unk0;
    int unk4[2];
    void **unkC;
    int unk10[2];
    int unk18;
    int unk1c;
} Unk_021c7770;

typedef struct {
    char pad0[0x48];
    int unk48;
    char pad4c[8];
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    char pad6c[4];
    int unk70[(0x420 - 0x70) / 4];
    char pad420[0xa];
    u16 unk42a;
    char pad42c[0x574 - 0x42c];
    Unk_021c7770 unk574;
} Struct_ov000_0225dcc4;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
} Struct_02096fa8;

typedef struct {
    char pad0[0xa];
    u16 unka;
    u32 unkc_0 : 8;
    int unkc_8 : 18;
    int unkc_26 : 4;
} UnkScrollBar;

extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;
extern UnkScrollBar data_ov000_0225e0e4;
extern Struct_02096fa8 data_02096fa8;
extern Unk02094c60 data_02094c60;
extern const char data_ov000_0225a57c[];

extern void func_ov000_021b6bc0(void *list, int value);
extern void func_ov000_021b671c(void *list);
extern int func_ov000_021b6bc8(void *list);
extern void func_ov000_021c7020(int arg0);
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetStartPoint(int *x, int *y);
extern int func_ov000_021c52d4(int x, int y);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void Touch_GetPoint(int *x, int *y);
extern void func_ov000_021c5360(int key);
extern unsigned int Touch_IsPressed(void);
extern void func_ov000_021c71f0(int arg0);
extern int func_ov000_021c6628(int arg0);
extern void func_ov000_021c693c(void);
extern int func_ov000_021c66a4(void);
extern void func_ov000_021c7770(Unk_021c7770 *arg0, const char *name);

void func_ov000_021c4c28(void) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;

    func_ov000_021b6bc0(&data_ov000_0225e0e4, state->unk64);
    func_ov000_021b671c(&data_ov000_0225e0e4);
    func_ov000_021c7020(func_ov000_021b6bc8(&data_ov000_0225e0e4));
    if (Touch_IsHeld() || func_02006590()) {
        int x;
        int y;
        int key;

        Touch_GetStartPoint(&x, &y);
        key = func_ov000_021c52d4(x, y);
        if (key >= 0) {
            if (state->unk54 != key) {
                state->unk54 = key;
                Sound_PlayEffect(0x38, -1, 0, 1);
            }
            if (func_02006590()) {
                Touch_GetPoint(&x, &y);
                if (key == func_ov000_021c52d4(x, y)) {
                    func_ov000_021c5360(state->unk54);
                }
            }
        } else if (y >= 0xa9 && y < 0xbb) {
            int tab = (x - 0x30) / 0x38;

            if (x >= 0x30 && tab < 3 && (x - 0x30) % 0x38 < 0x30 && Touch_IsPressed()) {
                func_ov000_021c71f0(tab);
            }
        } else if (y >= 8 && y < 0x1a) {
            if (Touch_IsPressed()) {
                if (data_02096fa8.unk4_0 == 0) {
                    int left = func_ov000_021c6628(0) + 2;
                    int index = (x - left) / 12;

                    if (x >= left && index < state->unk68) {
                        state->unk60 = index;
                    }
                } else {
                    int left = func_ov000_021c6628(0);
                    int i;

                    for (i = 0; i < state->unk68; i++) {
                        if (state->unk70[i] == 0) {
                            break;
                        }
                        if (x >= left && x < left + state->unk70[i]) {
                            state->unk60 = i;
                        }
                        left += state->unk70[i];
                    }
                    if (x >= left && x < left + 8) {
                        state->unk60 = i;
                    }
                }
            }
        } else if (state->unk5c == 3 && x <= 0x20 && Touch_IsPressed()) {
            func_ov000_021c71f0(0);
            state->unk54 = state->unk58;
            Sound_PlayEffect(0x42, -1, 0, 1);
        }
    } else if (data_02094c60.unk46 & 0x20) {
        if (state->unk54 % 11 == 0) {
            state->unk54 += 10;
        } else {
            state->unk54--;
        }
        if (state->unk5c != 3) {
            if (state->unk54 == 0x2c || state->unk54 == 0x42) {
                state->unk54 -= 11;
            }
        }
    } else if (data_02094c60.unk46 & 0x10) {
        if (state->unk54 % 11 == 10) {
            state->unk54 -= 10;
        } else {
            state->unk54++;
        }
        if (state->unk5c != 3) {
            if (state->unk54 == 0x2c || state->unk54 == 0x42) {
                state->unk54 -= 11;
            }
        }
    } else if (data_02094c60.unk46 & 0x40) {
        if (state->unk54 / 11 > 0) {
            state->unk54 -= 11;
        } else if (state->unk64 != 0) {
            func_ov000_021c7020(state->unk64 - 1);
        }
        if (state->unk5c != 3) {
            if (state->unk54 == 0x2c || state->unk54 == 0x42) {
                state->unk54 -= 11;
            }
        }
    } else if (data_02094c60.unk46 & 0x80) {
        if (state->unk54 / 11 < 6) {
            state->unk54 += 11;
        } else if (state->unk64 + 7 < state->unk42a) {
            func_ov000_021c7020(state->unk64 + 1);
        }
        if (state->unk5c != 3) {
            if (state->unk54 != 0x2c) {
                if (state->unk54 == 0x42) {
                    state->unk54 -= 11;
                }
            } else {
                state->unk54 += 11;
            }
        }
    } else if (data_02094c60.unk44 & 1) {
        func_ov000_021c5360(state->unk54);
    } else if (data_02094c60.unk44 & 2) {
        if (state->unk5c == 3) {
            func_ov000_021c71f0(0);
            state->unk54 = state->unk58;
        } else {
            func_ov000_021c693c();
        }
        Sound_PlayEffect(0x42, -1, 0, 1);
    } else if (state->unk5c == 3) {
        if (data_02094c60.unk44 & 0x300) {
            func_ov000_021c71f0(0);
            state->unk54 = state->unk58;
        }
    } else if (data_02094c60.unk44 & 0x200) {
        func_ov000_021c71f0(state->unk5c == 0 ? 2 : state->unk5c - 1);
    } else if (data_02094c60.unk44 & 0x100) {
        func_ov000_021c71f0(state->unk5c == 2 ? 0 : state->unk5c + 1);
    } else if (data_02094c60.unk44 & 8) {
        if (func_ov000_021c66a4()) {
            state->unk48 = 1;
            func_ov000_021c7770(&state->unk574, data_ov000_0225a57c);
            Sound_PlayEffect(0x3a, -1, 0, 1);
        }
    }
}
