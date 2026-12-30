typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;

typedef struct Script Script;
struct SoundEntry;

typedef struct {
    Script *unk0;
    char pad4[4];
    int unk8;
    char padc[0x1bc];
    int unk1c8;
    char pad1cc[0x10];
    int unk1dc;
    int unk1e0;
    char pad1e4[0xc];
    int unk1f0;
    u32 unk1f4;
    char pad1f8[4];
    int unk1fc;
    int unk200;
} UnkStruct;

typedef struct {
    s16 unk0;
    s16 unk2;
} UnkPos;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

extern Unk02094c60 data_02094c60;
extern UnkPos data_ov005_021c0418[];
extern s16 data_ov005_021c041a[][2];
extern unsigned int Touch_IsHeld(void);
extern unsigned int Touch_IsPressed(void);
extern void Touch_GetPoint(int *x, int *y);
extern int func_02006590(void);
extern int func_02006498(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov005_021bc740(UnkStruct *self) {
    int x;
    int y;
    int moved = 0;
    int confirm = 0;
    int i;
    int found;
    int pressed = data_02094c60.unk44;
    int repeat = data_02094c60.unk46;
    int cancel = 0;
    int index;
    int slot;
    int value;
    int flags;
    void *object;

    if (self->unk1fc == 0) {
        if (Touch_IsHeld() || func_02006590()) {
            Touch_GetPoint(&x, &y);
            found = -1;
            for (i = 0; i < 10; i++) {
                slot = i % 2 * 5 + i / 2;
                if ((self->unk1f4 & (1 << slot)) && x >= data_ov005_021c0418[slot].unk0
                    && x < data_ov005_021c0418[slot].unk0 + 0x20 && y >= data_ov005_021c0418[slot].unk2
                    && y < data_ov005_021c0418[slot].unk2 + 0x40) {
                    index = slot;
                    found = 0;
                    break;
                }
            }
            self->unk1e0 = 0;
            if (found == 0 && (self->unk1f4 & (1 << index))) {
                if (index != self->unk1dc) {
                    moved = 1;
                    self->unk1dc = index;
                }
                if (func_02006498() && index == self->unk1f0) {
                    if (self->unk1c8 >= 0x96) {
                        self->unk8 = 0;
                        self->unk200 = 1;
                    } else {
                        Sound_PlayEffect(0x46, -1, 0, 1);
                    }
                }
                if (Touch_IsPressed()) {
                    self->unk1f0 = index;
                }
            } else if (Touch_IsPressed()) {
                self->unk1f0 = -1;
            }
            if (x >= 0x50 && x < 0xb0 && y >= 0xa4 && y < 0xb8) {
                confirm = 1;
                self->unk1e0 = 1;
                if (func_02006590()) {
                    if (self->unk1c8 < 0x96 || !(self->unk1f4 & (1 << self->unk1dc))) {
                        Sound_PlayEffect(0x46, -1, 0, 1);
                        confirm = 0;
                        self->unk1e0 = 0;
                    } else {
                        self->unk8 = 0;
                        self->unk200 = 1;
                    }
                }
            }
            if (x >= 0xe0 && x < 0xf8 && y >= 0xa4 && y < 0xbc) {
                cancel = 1;
                self->unk1e0 = 2;
                if (func_02006590()) {
                    self->unk8 = 1;
                    self->unk200 = 1;
                }
            }
        } else if (pressed & 1) {
            if (self->unk1c8 < 0x96 || !(self->unk1f4 & (1 << self->unk1dc))) {
                Sound_PlayEffect(0x46, -1, 0, 1);
            } else {
                confirm = 1;
                self->unk8 = 0;
                self->unk200 = 1;
            }
        } else if (pressed & 2) {
            cancel = 1;
            self->unk8 = 1;
            self->unk200 = 1;
        } else if ((repeat & 0x30) && self->unk1f4 != 0) {
            self->unk1e0 = 0;
            if (repeat & 0x20) {
                do {
                    self->unk1dc--;
                    if (self->unk1dc < 0) {
                        self->unk1dc = 9;
                    }
                } while (!(self->unk1f4 & (1 << self->unk1dc)));
            } else if (repeat & 0x10) {
                do {
                    self->unk1dc++;
                    if (self->unk1dc >= 10) {
                        self->unk1dc = 0;
                    }
                } while (!(self->unk1f4 & (1 << self->unk1dc)));
            }
            moved = 1;
        }
    }
    if (self->unk1fc > 0) {
        self->unk1fc--;
    }
    if (moved) {
        Sound_PlayEffect(0x38, -1, 0, 1);
    }

    object = Script_FindObject(self->unk0, 5, 15);
    value = self->unk1f4 ? 0x71 : 0;
    ScriptObject_SetValue(object, 3, data_ov005_021c0418[self->unk1dc].unk0 - 3);
    ScriptObject_SetValue(object, 4, data_ov005_021c041a[self->unk1dc][0] - 8);
    ScriptObject_SetValue(object, 15, 1);
    ScriptObject_SetValue(object, 16, self->unk1dc % 5 * 2 + 4);
    ScriptObject_SetValue(object, 12, 0);
    ScriptObject_SetValue(object, 13, self->unk1e0 == 0 ? 0x24 : 0x23);
    ScriptObject_SetValue(object, 0, value);

    object = Script_FindObject(self->unk0, 5, 23);
    flags = 0x41;
    if (confirm) {
        flags |= 2;
    }
    ScriptObject_SetValue(object, 12, 0);
    if (self->unk1c8 < 0x96 || self->unk1f4 == 0) {
        value = 10;
    } else {
        value = self->unk1e0 == 1 ? 9 : 7;
    }
    ScriptObject_SetValue(object, 13, value);
    ScriptObject_SetValue(object, 0, flags);

    object = Script_FindObject(self->unk0, 5, 24);
    flags = 0x41;
    if (cancel) {
        flags |= 2;
    }
    ScriptObject_SetValue(object, 12, 0);
    ScriptObject_SetValue(object, 13, self->unk1e0 == 2 ? 1 : 0);
    ScriptObject_SetValue(object, 0, flags);
    return 1;
}
