typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEntry SoundEntry;
typedef struct Sprite Sprite;
typedef struct SpriteCell SpriteCell;
typedef struct SpriteMatrix SpriteMatrix;

typedef struct CellAnimation {
    u8 pad0[0x2c];
    SpriteCell *currentCell;
} CellAnimation;

typedef struct {
    int x, y;
} Vec2;

typedef struct {
    int x, y, width, height;
} Rect;

typedef struct {
    Rect unk0[6][3];
} Struct_ov014_02260034;

typedef struct {
    u8 pad0[0x160];
    CellAnimation *unk160[9];
    void *unk184[4][2];
    u8 pad1a4[4];
    u32 unk1a8_0 : 1;
    u32 unk1a8_1 : 4;
    u32 unk1a8_5 : 1;
    u32 unk1a8_6 : 4;
    u32 unk1a8_10 : 1;
    u32 unk1a8_11 : 4;
    u32 unk1a8_15 : 8;
    u32 unk1a8_23 : 8;
    u32 unk1a8_31 : 1;
    u8 pad1ac[1];
    u8 unk1ad;
} UnkStruct_ov014_022601e0;

typedef struct {
    u8 pad0[0x44];
    u16 unk44, unk46;
} Unk02094c60;

typedef struct {
    int unk0;
    u32 language : 3;
} Struct_02096fa8;

extern UnkStruct_ov014_022601e0 data_ov014_022601e0;
extern Unk02094c60 data_02094c60;
extern Struct_ov014_02260034 data_ov014_02260034;
extern Struct_02096fa8 gSave;
extern Vec2 data_ov014_0225fca4[];

extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);
extern u32 Touch_IsHeld(void);
extern void Touch_GetPoint(int *x, int *y);
extern u32 func_02006590(void);
extern void CellAnimation_SetActive(CellAnimation *sprite, int active);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern Sprite *func_0201c010(int engine, const SpriteCell *cell, const int *position, u16 affine,
    int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset,
    int paletteOffset, int mode, int mosaic);

void func_ov014_0225ec78(int arg0)
{
    UnkStruct_ov014_022601e0 *work = &data_ov014_022601e0;
    int changed = 0;
    int touched = work->unk1a8_10;
    int base;
    int index;
    CellAnimation *sprite;
    int x, y;
    int pos[2];

    if (!arg0) {
        if (work->unk1a8_0) {
            if (data_02094c60.unk44 & 0x40) {
                if (work->unk1a8_1 != 0) {
                    work->unk1a8_1--;
                } else {
                    work->unk1a8_1 = 1;
                }
                changed = 1;
                Sound_PlayEffect(0x4c, -1, 0, 1);
            } else if (data_02094c60.unk44 & 0x80) {
                if (work->unk1a8_1 == 1) {
                    work->unk1a8_1 = 0;
                } else {
                    work->unk1a8_1++;
                }
                changed = 1;
                Sound_PlayEffect(0x4c, -1, 0, 1);
            }
        }
        if (Touch_IsHeld()) {
            Struct_ov014_02260034 rects = data_ov014_02260034;
            int language = gSave.language;
            int i;

            Touch_GetPoint(&x, &y);
            touched = 0;
            switch (work->unk1a8_0) {
            case 0:
                i = 2;
                if (rects.unk0[language][i].x <= x
                    && x < rects.unk0[language][i].x + rects.unk0[language][i].width
                    && rects.unk0[language][i].y <= y
                    && y < rects.unk0[language][i].y + rects.unk0[language][i].height) {
                    work->unk1a8_1 = 0;
                    touched = 1;
                    changed = 1;
                }
                break;
            case 1:
                for (i = 0; i < 2; i++) {
                    if (rects.unk0[language][i].x <= x
                        && x < rects.unk0[language][i].x + rects.unk0[language][i].width
                        && rects.unk0[language][i].y <= y
                        && y < rects.unk0[language][i].y + rects.unk0[language][i].height) {
                        work->unk1a8_1 = i;
                        touched = 1;
                        changed = 1;
                        break;
                    }
                }
                break;
            }
        }
        work->unk1a8_10 = touched;
        if (func_02006590() && touched) {
            work->unk1a8_5 = 1;
            Sound_PlayEffect(0x3a, -1, 0, 1);
        }
        if (data_02094c60.unk44 & 1) {
            changed = 1;
            work->unk1a8_5 = 1;
            Sound_PlayEffect(0x3a, -1, 0, 1);
        }
        if (changed) {
            CellAnimation_SetActive(work->unk160[work->unk1a8_6], 0);
        }
    }
    base = (work->unk1a8_5 + 1) * 3;
    index = base + work->unk1a8_1;
    index += work->unk1a8_0;
    sprite = work->unk160[index];
    if (changed) {
        CellAnimation_SetFrame(sprite, 0);
    }
    CellAnimation_SetActive(sprite, 1);
    NNS_G2dTickCellAnimation(sprite, 0x1000);
    work->unk1a8_6 = index;
    sprite = work->unk160[work->unk1a8_6];
    pos[0] = 0x80000;
    pos[1] = 0x60000;
    func_0201c010(2, sprite->currentCell, pos, 0, 0, 0, 0x11, 0,
        data_ov014_0225fca4[3].x, data_ov014_0225fca4[3].y, 1, 0);
}
