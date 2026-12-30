typedef unsigned short u16;

typedef struct CellAnimation CellAnimation;
typedef struct TextState TextState;

typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
    CellAnimation *unk10[27];
} Unk_0225fb84;

typedef struct {
    char pad0[0x48];
    int unk48;
    char pad4c[4];
    int unk50;
    char pad54[0x1a0];
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
    char pad204[0x293c];
    Unk_0225fb84 unk2b40;
} UnkOv022_02267e44;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern TextState data_02093df0;

extern int func_ov022_02262c64(void);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern void func_ov022_0225f370(Unk_0225fb84 *arg0, int arg1, int x, int y, int arg4, int arg5);
extern void func_ov022_0225f3e4(Unk_0225fb84 *arg0, int arg1, int x, int y, int arg4, int arg5);
extern int func_ov022_02262ea8(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

void func_ov022_02262488(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int frame = func_ov022_02262c64();
    int i;
    int row;
    int y;
    int page;

    if (scene->unk48 == 4) {
        for (i = 0; i < 4; i++) {
            CellAnimation_SetFrame(scene->unk2b40.unk10[i + 1], 0);
        }
    } else {
        for (i = 0; i < 11; i++) {
            NNS_G2dTickCellAnimation(scene->unk2b40.unk10[i + 1], 0x1000);
        }
        if (scene->unk50 == 0) {
            int step;
            int row = scene->unk1fc;
            int decided = scene->unk1f4;

            if (row >= 3) {
                row = 3;
            }
            if (decided != 0) {
                if (decided & ~0x1b) {
                    step = decided / 240;
                    if (step >= 2) {
                        step = 2;
                    }
                    func_ov022_0225f370(&scene->unk2b40, 2, 0x62, row * 24 + 0x41, 1, step + 9);
                }
            } else {
                func_ov022_0225f3e4(&scene->unk2b40, 2, 0x66, row * 24 + 0x51, 1, 0x1a);
            }
        }
        {
            int step;
            int row = scene->unk200;
            int decided = scene->unk1f8;

            if (row >= 3) {
                row = 3;
            }
            if (decided != 0) {
                if (decided & ~0x1b) {
                    step = decided / 240;
                    if (step >= 2) {
                        step = 2;
                    }
                    func_ov022_0225f370(&scene->unk2b40, 2, 0xe0, row * 24 + 0x41, 1, step + 6);
                }
            } else {
                func_ov022_0225f3e4(&scene->unk2b40, 2, 0xe4, row * 24 + 0x51, 1, 0x1a);
            }
        }
    }
    for (row = 0, y = 0x4c; row < 4; row++, y += 24) {
        func_ov022_0225f370(&scene->unk2b40, 2, 0x45, y, 1, row + 1);
    }
    func_ov022_0225f3e4(&scene->unk2b40, 2, 0xdc, 8, 1, frame + 0x2d);
    page = func_ov022_02262ea8() + 3;
    Text_InitArea(&data_02093df0, 15, 2);
    Text_WriteMap(&data_02093df0, G2S_GetBG1ScrPtr() + 0x24e, page * 30 + 0x101, 0);
}
