typedef unsigned short u16;

typedef struct Script Script;

typedef struct {
    short unk0;
    short unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Unk021be8c0;

typedef struct {
    Script *script;
    char pad4[0x10];
    int unk14;
    int unk18;
    char pad1C[0x18];
    int unk34;
    char pad38[0x24];
    int unk5C;
    int unk60;
    int unk64;
} Unk021bb7d0;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

/* Cells of the 5 x 4 grid that the cursor can stop on. */
#define IS_BUTTON(col, row) \
    (((col) >= 1 && (col) <= 3 && (row) == 2) || ((col) == 2 && (row) == 3) || \
     ((col) == 4 && ((row) == 2 || (row) == 3)))

extern Unk02094c60 data_02094c60;
extern Unk021be8c0 data_ov004_021be8c0[][5];

extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_ov004_021bb840(Unk021bb7d0 *self);
extern int func_0202d420(void);
extern void func_0202d7fc(int a, int b, int c, int d);

int func_ov004_021bba14(Unk021bb7d0 *self) {
    int pressed = data_02094c60.unk44;
    int repeated = data_02094c60.unk46;
    void *object;
    Unk021be8c0 *entry;
    int moved = 0;
    int chosen = 0;

    if (Touch_IsHeld() || func_02006590()) {
        int x;
        int y;
        int col;
        int row;

        Touch_GetPoint(&x, &y);
        col = (x - 0x13) / 45;
        row = (y - 8) / 45;
        if (col >= 0 && col < 5 && row >= 0 && row < 4 && IS_BUTTON(col, row)) {
            if (col != self->unk14 || row != self->unk18) {
                self->unk14 = col;
                self->unk18 = row;
                moved = 1;
            }
            if (func_02006590()) {
                chosen = 1;
            }
        }
    } else if (pressed & 1) {
        chosen = 1;
    } else if (repeated & 0xf0) {
        if (repeated & 0x20) {
            do {
                self->unk14--;
                if (self->unk14 < 0) {
                    self->unk14 = 4;
                }
            } while (!IS_BUTTON(self->unk14, self->unk18));
        } else if (repeated & 0x10) {
            do {
                self->unk14++;
                if (self->unk14 >= 5) {
                    self->unk14 = 0;
                }
            } while (!IS_BUTTON(self->unk14, self->unk18));
        } else if (repeated & 0x40) {
            if (self->unk14 != 4 || (self->unk18 != 2 && self->unk18 != 3)) {
                do {
                    self->unk18--;
                    if (self->unk18 < 0) {
                        self->unk18 = 3;
                    }
                } while (!IS_BUTTON(self->unk14, self->unk18));
            }
        } else if (repeated & 0x80) {
            if (self->unk14 != 4 || (self->unk18 != 2 && self->unk18 != 3)) {
                do {
                    self->unk18++;
                    if (self->unk18 >= 4) {
                        self->unk18 = 0;
                    }
                } while (!IS_BUTTON(self->unk14, self->unk18));
            }
        }
        moved = 1;
    }
    if (moved) {
        int x;
        int y;

        object = Script_FindObject(self->script, 5, 1);
        entry = &data_ov004_021be8c0[self->unk18][self->unk14];
        x = entry->unk0 - 3;
        y = entry->unk2 - 1;
        ScriptObject_SetValue(object, 3, x);
        ScriptObject_SetValue(object, 4, y);
        ScriptObject_SetValue(object, 12, entry->unkC);
        ScriptObject_SetValue(object, 0, 7);
    }
    if (chosen) {
        func_ov004_021bb840(self);
    } else if (self->unk34 && self->unk5C >= 0 && func_0202d420() < 0) {
        self->unk64++;
        if (self->unk64 >= 300) {
            self->unk64 = 0;
            func_0202d7fc(self->unk5C, 1, 0, -1);
        }
    }
    return 1;
}
