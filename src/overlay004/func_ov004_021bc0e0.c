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
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

typedef struct {
    Script *script;
    char pad4[0x10];
    int unk14;
    int unk18;
    char pad1c[0x10];
    int unk2c;
} Unk021bc0e0;

extern Unk02094c60 data_02094c60;
extern Entry_021be730 data_ov004_021be730[][5];

extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Script_GetSharedValue(int index);
extern void func_020202fc(int, int);
extern void *Script_FindObject(Script *script, int type, int index);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov004_021bc0e0(Unk021bc0e0 *self) {
    int pressed = 0;
    int x;
    int y;
    int column;
    int row;
    Entry_021be730 *entry;
    void *object;
    int flags;

    if (data_02094c60.unk44 & 3) {
        pressed = 1;
    } else if (Touch_IsHeld() || func_02006590()) {
        Touch_GetPoint(&x, &y);
        column = (x - 0x13) / 45;
        row = (y - 8) / 45;
        if (column >= 0 && column < 5 && row >= 0 && row < 4) {
            if ((column >= 1 && column <= 3 && row >= 0 && row < 4)
                || (column == 4 && (row == 2 || row == 3))) {
                entry = &data_ov004_021be730[row][column];
                if (entry->unk10 == 10) {
                    self->unk14 = column;
                    self->unk18 = row;
                    if (func_02006590()) {
                        pressed = 1;
                    }
                }
            }
        }
    }
    if (pressed) {
        self->unk2c = 1;
        Sound_PlayEffect(0x42, -1, 0, 1);
        func_020202fc(0, Script_GetSharedValue(0) | 0x2000);
        entry = &data_ov004_021be730[self->unk18][self->unk14];
        object = Script_FindObject(self->script, 5, entry->unk4 + 2);
        flags = ScriptObject_GetValueThunk(object, 0) | 8;
        ScriptObject_SetValue(object, 0, flags);
    }
    return 1;
}
