typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} CellAnimation;

typedef struct {
    u8 pad0[8];
    CellAnimation *unk8;
    u8 padC[0x60];
    u8 unk6C;
} UnkStruct;

extern UnkStruct data_ov015_0226b9c4;
extern void func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);
extern u32 CellAnimation_GetFrame(CellAnimation *sprite);
extern int func_02013010(void);
extern void CellAnimation_SetActive(CellAnimation *sprite, int active);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);

void func_ov015_02265fd0(int value, int y) {
    UnkStruct *work = &data_ov015_0226b9c4;
    CellAnimation *sprite;
    u8 saved;
    Vec2 pos;

    pos.x = (value * 86 / 255 + 0x99) << 12;
    pos.y = (y + 8) << 12;
    saved = work->unk6C;
    sprite = work->unk8;
    func_0201c010((void *)2, sprite->unk2c, &pos, 0, 0, 0, 0x11, 0, 0x80, 0, 0, 0);
    if (CellAnimation_GetFrame(sprite) != func_02013010() * 5) {
        CellAnimation_SetActive(sprite, 1);
    } else {
        CellAnimation_SetActive(sprite, 0);
    }
    NNS_G2dTickCellAnimation(work->unk8, 0x1000);
    work->unk6C = saved;
}
