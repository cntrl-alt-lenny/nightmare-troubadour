typedef short s16;
typedef unsigned short u16;

typedef struct Script Script;

typedef struct {
    s16 unk0;
    s16 unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Entry_021be730;

typedef struct {
    Script *script;
    char pad4[8];
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    char pad1C[4];
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    char pad34[4];
    int unk38[8];
    int unk58;
} Unk021bc36c;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

typedef struct {
    Script *script;
    char pad4[8];
    int unkC;
} Unk021bd990;

extern Unk02094c60 data_02094c60;
extern Unk021bd990 data_ov004_021beda4;
extern Entry_021be730 data_ov004_021be730[][5];

extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Script_GetSharedValue(int index);
extern int func_020202fc(int index, int value);
extern int func_ov004_021bd990(Unk021bd990 *self, int index);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_ov004_021bc36c(Unk021bc36c *self);

int func_ov004_021bc80c(Unk021bc36c *self) {
    void *object;
    int x;
    int y;
    Entry_021be730 *entry;
    u16 pressed = data_02094c60.unk44;
    u16 repeated = data_02094c60.unk46;
    int moved;
    int selected = 0;

    moved = 0;

    if (self->unk20 == 0) {
        moved = 1;
        self->unk20 = moved;
    } else if (self->unk24 != 0) {
        self->unk14 = 4;
        self->unk18 = 3;
        self->unk24 = 0;
        moved = 1;
    } else if (Touch_IsHeld() || func_02006590()) {
        int x;
        int y;
        int column;
        int row;

        Touch_GetPoint(&x, &y);
        column = (x - 0x13) / 45;
        row = (y - 8) / 45;
        if (column >= 0 && column < 5 && row >= 0 && row < 4) {
            if ((column >= 1 && column <= 3 && row >= 0 && row < 4) ||
                (column == 4 && (row == 2 || row == 3))) {
                if (column != self->unk14 || row != self->unk18) {
                    self->unk14 = column;
                    self->unk18 = row;
                    moved = 1;
                }
                if (func_02006590()) {
                    selected = 1;
                }
            }
        }
    } else if (pressed & 1) {
        selected = 1;
    } else if ((repeated & 2) && self->unk58 == 0) {
        self->unk2C = 1;
        Sound_PlayEffect(0x42, -1, 0, 1);
        func_020202fc(0, Script_GetSharedValue(0) | 0x2000);
    } else if (repeated & 0x202) {
        Sound_PlayEffect(0x38, -1, 0, 1);
        self->unk58--;
        if (self->unk58 < 0) {
            self->unk58 = 0;
        }
        func_ov004_021bd990(&data_ov004_021beda4, self->unk58);
    } else if (repeated & 0x100) {
        Sound_PlayEffect(0x38, -1, 0, 1);
        self->unk58++;
        if (self->unk58 >= 8) {
            self->unk58 = 7;
        }
        func_ov004_021bd990(&data_ov004_021beda4, self->unk58);
    } else if (repeated & 0xf0) {
        Sound_PlayEffect(0x38, -1, 0, 1);
        if (repeated & 0x20) {
            do {
                self->unk14--;
                if (self->unk14 < 0) {
                    self->unk14 = 4;
                }
            } while (!((self->unk14 >= 1 && self->unk14 <= 3 && self->unk18 >= 0 && self->unk18 < 4) ||
                       (self->unk14 == 4 && (self->unk18 == 2 || self->unk18 == 3))));
        } else if (repeated & 0x10) {
            do {
                self->unk14++;
                if (self->unk14 >= 5) {
                    self->unk14 = 0;
                }
            } while (!((self->unk14 >= 1 && self->unk14 <= 3 && self->unk18 >= 0 && self->unk18 < 4) ||
                       (self->unk14 == 4 && (self->unk18 == 2 || self->unk18 == 3))));
        } else if (repeated & 0x40) {
            if (self->unk14 != 4 || (self->unk18 != 2 && self->unk18 != 3)) {
                do {
                    self->unk18--;
                    if (self->unk18 < 0) {
                        self->unk18 = 3;
                    }
                } while (!((self->unk14 >= 1 && self->unk14 <= 3 && self->unk18 >= 0 && self->unk18 < 4) ||
                           (self->unk14 == 4 && (self->unk18 == 2 || self->unk18 == 3))));
            }
        } else if (repeated & 0x80) {
            if (self->unk14 != 4 || (self->unk18 != 2 && self->unk18 != 3)) {
                do {
                    self->unk18++;
                    if (self->unk18 >= 4) {
                        self->unk18 = 0;
                    }
                } while (!((self->unk14 >= 1 && self->unk14 <= 3 && self->unk18 >= 0 && self->unk18 < 4) ||
                           (self->unk14 == 4 && (self->unk18 == 2 || self->unk18 == 3))));
            }
        }
        moved = 1;
    }
    if (moved) {
        object = Script_FindObject(self->script, 5, 1);
        entry = &data_ov004_021be730[self->unk18][self->unk14];
        x = entry->unk0 - 3;
        y = entry->unk2 - 1;
        ScriptObject_SetValue(object, 3, x);
        ScriptObject_SetValue(object, 4, y);
        ScriptObject_SetValue(object, 12, entry->unkC);
        ScriptObject_SetValue(object, 0, 7);
    }
    if (selected) {
        func_ov004_021bc36c(self);
    }
    return 1;
}
