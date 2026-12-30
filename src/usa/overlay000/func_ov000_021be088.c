#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include "../game/save.h"
#include "../game/sprite_cell.h"

extern void func_ov000_021be3b4(void);
extern void Ov000_SetBlendWeights(int screen, int first, int second);
extern void func_ov000_021b5c3c(int screen, int first, int second);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);
extern int func_02000b40(TextState *text);
extern void func_0200597c(TextState *text, int delay);
extern void func_ov000_021be8fc(void);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern Sprite *func_0201be68(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov000_021be088(void)
{
    int typing;
    Ov000_0225cf5c *story = &data_ov000_02273fbc;
    int phase = story->phase;
    int time = -1;

    func_ov000_021be3b4();
    switch (phase) {
    case 1:
        time = 1;
        /* fall through */
    case 3: {
        int x, y;
        time = story->fade + time * 16;
        if (time > 255) {
            time = 255;
        } else if (time < 0) {
            time = 0;
        }
        Ov000_SetBlendWeights(1, 12, 4);
        func_ov000_021b5c3c(1, 4, 0x33);
        Ov000_ShowPlanes(1, 4);
        x = time >> 1;
        y = ((x * 128 - x * x / 2) * 64) / 8192 - 64;
        REG_DB_BG2OFS = ((u32)y << 16) & 0x1ff0000;
        REG_DB_BG3OFS = ((u32)y << 16) & 0x1ff0000;
        story->fade = (u8)time;
        if (time == 255) {
            phase++;
        } else if (time == 0) {
            Ov000_HidePlanes(1, 12);
            phase = 0;
        }
        break;
    }
    case 2: {
        TextState *text = &story->unk74;
        Ov000_ShowPlanes(1, 12);
        func_02000b40(text);
        if (!Text_IsFull(text) && !Text_IsFinished(text)) {
            story->unk12c_18 = 1;
        } else {
            story->unk12c_18 = 0;
        }
        typing = !Text_IsFull(text) && !Text_IsFinished(text);
        if (!typing) {
            story->hurry = 0;
            func_0200597c(text, gSave.language == 0 ? 5 : 2);
        }
        func_ov000_021be8fc();
        if (story->hurry) {
            if (typing) {
                func_0200597c(text, 0);
            } else if (!Text_IsFinished(text)) {
                MI_CpuClearFast(text->tiles, 0x1880);
                text->unk20_0 = 0;
                text->y = text->startY;
            }
        } else {
            func_0200597c(text, 5);
        }
        if (story->waitsForKey && (Text_IsFull(text) || Text_IsFinished(text))) {
            int position[2];
            CellAnimation *icon;

            position[0] = 231 << 12;
            position[1] = 168 << 12;
            icon = story->icons[1];
            NNS_G2dTickCellAnimation(icon, 0x1000);
            func_0201be68(2, icon->currentCell, position, 0, 0, 0, 17, 0, 0x1f800, 0x400, 0, 0);
        }
        break;
    }
    }
    story->phase = (u8)phase;
}
