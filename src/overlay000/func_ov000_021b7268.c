typedef unsigned short u16;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    int unk0[2];
} FramePair;

typedef struct {
    char pad0[0x2c];
} AnimationControl;

typedef struct {
    AnimationControl control;
    void *unk2c;
} CellAnimation;

typedef struct {
    char pad0[0x34];
} TextState;

typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
} Entry;

typedef struct {
    char pad0[8];
    CellAnimation *unk8[2];
    char pad10[8];
    unsigned int unk18_0 : 4;
    unsigned int unk18_4 : 8;
    unsigned int unk18_12 : 1;
    unsigned int unk18_13 : 4;
    unsigned int unk18_17 : 4;
    unsigned int unk18_21 : 4;
    unsigned int unk18_25 : 4;
    unsigned int unk18_29 : 3;
    unsigned int unk1c_0 : 1;
    int unk20;
    int unk24;
    int unk28;
    Entry unk2c;
    Entry unk34[8];
    TextState unk74;
    const char *unka8;
} Ov000Unk;

extern FramePair data_ov000_02257f40;

extern int func_0201bac4(int layer);
extern void Ov000_ShowPlanes(int screen, int planes);
extern int func_ov000_021b7684(Ov000Unk *obj, int x, int y, Entry *cur);
extern int func_ov000_021b77b8(Ov000Unk *obj);
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern int func_0201c010(int arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);
extern unsigned int NNS_G2dGetAnimCtrlCurrentFrame(AnimationControl *control);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern void *Layer_GetTiles(int layer);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern u16 *Layer_GetMap(int layer);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern void func_ov000_021b6db0(Ov000Unk *obj, Entry entry, int arg2);
extern void func_ov000_021b7754(Ov000Unk *obj);

void func_ov000_021b7268(Ov000Unk *obj) {
    switch (obj->unk18_0) {
    case 0:
        break;
    case 1: {
        int planes = func_0201bac4(obj->unk18_13);
        Entry *entry;

        Ov000_ShowPlanes(obj->unk18_12, planes | func_0201bac4(obj->unk18_17));
        entry = &obj->unk2c;
        obj->unk1c_0 = func_ov000_021b7684(obj, entry->unk0, entry->unk2, entry) ? 1 : 0;
        if (!func_ov000_021b77b8(obj)) {
            obj->unk18_0 = 3;
            return;
        }
        G2d_ApplyCellFrame(obj->unk8[obj->unk1c_0], 0);
        obj->unk18_0++;
        return;
    }
    case 2: {
        int index = obj->unk1c_0;
        CellAnimation *sprite = obj->unk8[index];
        Vec2 pos;
        FramePair frames = data_ov000_02257f40;
        int x;

        x = obj->unk2c.unk0 << 15;
        x += index << 15;
        pos.x = x;
        pos.y = (obj->unk2c.unk2 << 15) - (obj->unk1c_0 << 13);
        func_0201c010(1, sprite->unk2c, &pos, 0, 0, 0, 0, 0, 0x8080, 0x1e0, 0, 0);
        if (frames.unk0[index] == NNS_G2dGetAnimCtrlCurrentFrame(&sprite->control)) {
            func_0201bac4(obj->unk18_17);
            func_0201bac4(obj->unk18_13);
            obj->unk18_4 = 0;
            obj->unk18_0++;
        }
        NNS_G2dTickCellAnimation(obj->unk8[obj->unk1c_0], 0x1000);
        obj->unk18_4 = 0;
        return;
    }
    case 3: {
        int value = obj->unk18_4 + 0x20;

        if (value > 0xff) {
            char *tiles;
            u16 *map;
            Entry *area;
            const char *string = obj->unka8;
            TextState *text = &obj->unk74;
            Entry *entry = &obj->unk2c;
            int offset = obj->unk20 + (obj->unk28 + 0x11) * 32;

            value = 0xff;
            tiles = (char *)(offset + (unsigned int)Layer_GetTiles(obj->unk18_17));
            Text_InitArea(text, entry->unk4 - obj->unk2c.unk0,entry->unk6 - entry->unk2);
            Text_Draw(text, string, tiles, 5, 1, 10);
            map = Layer_GetMap(obj->unk18_17);
            Text_WriteMap(text, map + (obj->unk2c.unk0 +(entry->unk2 + 1) * 32), offset / 32, obj->unk18_21 + 1);
            area = &obj->unk2c;
            obj->unk28 += (area->unk4 - area->unk0) * (area->unk6 - area->unk2);
            obj->unk18_0++;
        }
        obj->unk18_4 = value;
        func_ov000_021b6db0(obj, obj->unk2c, obj->unk18_4);
        return;
    }
    case 4: {
        CellAnimation *sprite = obj->unk8[0];

        if (func_ov000_021b77b8(obj)) {
            G2d_ApplyCellFrame(sprite, 0);
        }
        func_ov000_021b7754(obj);
        obj->unk18_0++;
        break;
    }
    case 5:
        break;
    }
}
