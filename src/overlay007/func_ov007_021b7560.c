typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Script Script;

typedef struct {
    Script *unk0;
    char pad4[4];
    int unk8;
    char padC[4];
    int unk10;
    int unk14;
    char pad18[4];
    int unk1C;
    char pad20[0x48];
    int unk68[10];
} Unk021b71b8;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

extern Unk02094c60 data_02094c60;

extern int Script_GetSharedValue(int index);
extern void *Script_FindObject(Script *script, int type, int index);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern int func_ov007_021b6e48(Unk021b71b8 *arg0);
extern int func_ov007_021b71b8(Unk021b71b8 *arg0);

int func_ov007_021b7560(Unk021b71b8 *arg0) {
    int x;
    int y;
    int column;
    int row;
    void *object;
    int flags;
    int pressed;
    int repeated;
    int moved;
    int chosen;

    if (Script_GetSharedValue(0) & 1) {
        ScriptObject_SetValue(Script_FindObject(arg0->unk0, 3, 2), 0xb, 0);
        func_ov007_021b6e48(arg0);
        return 1;
    }
    if (arg0->unk1C > 0) {
        arg0->unk1C--;
        ScriptObject_SetValue(Script_FindObject(arg0->unk0, 3, 2), 0xb, 0);
        func_ov007_021b6e48(arg0);
        return 1;
    }

    ScriptObject_SetValue(Script_FindObject(arg0->unk0, 3, 2), 0xb, 0x1f);
    pressed = data_02094c60.unk44;
    repeated = data_02094c60.unk46;
    moved = 0;
    chosen = 0;
    if (Touch_IsHeld() != 0 || func_02006590() != 0) {
        Touch_GetPoint(&x, &y);
        column = (x + 0x28) / 48 - 1;
        row = (y + 0x30) / 72 - 1;
        if (column >= 0 && column < 5 && row >= 0 && row < 2) {
            arg0->unk10 = column;
            arg0->unk14 = row;
            moved = 1;
            if (func_02006590() != 0) {
                chosen = 1;
            }
        }
    } else if (pressed & 1) {
        chosen = 1;
    } else if (repeated & 0xf0) {
        if (repeated & 0x20) {
            arg0->unk10--;
            if (arg0->unk10 < 0) {
                arg0->unk10 = 4;
            }
        } else if (repeated & 0x10) {
            arg0->unk10++;
            if (arg0->unk10 >= 5) {
                arg0->unk10 = 0;
            }
        } else if (repeated & 0x40) {
            arg0->unk14--;
            if (arg0->unk14 < 0) {
                arg0->unk14 = 1;
            }
        } else if (repeated & 0x80) {
            arg0->unk14++;
            if (arg0->unk14 >= 2) {
                arg0->unk14 = 0;
            }
        }
        moved = 1;
    }

    if (moved) {
        object = Script_FindObject(arg0->unk0, 3, 2);
        flags = ScriptObject_GetValueThunk(object, 0) | 0x10;
        ScriptObject_SetValue(object, 3, (arg0->unk10 - 2) * 0x48);
        ScriptObject_SetValue(object, 4, arg0->unk14 == 0 ? 0x38 : -0x38);
        ScriptObject_SetValue(object, 0, flags);
    }
    if (chosen && arg0->unk68[arg0->unk10 + arg0->unk14 * 5] == 0) {
        func_ov007_021b71b8(arg0);
        ScriptObject_SetValue(Script_FindObject(arg0->unk0, 3, 2), 0xb, 0);
        arg0->unk8 = 1;
    }
    func_ov007_021b6e48(arg0);
    return 1;
}
