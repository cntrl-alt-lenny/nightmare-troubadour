#include "../game/sprite_cell.h"
#include "../game/scene2d.h"
#include "../game/ov020_position.h"
#include "../game/ov020_dialog.h"
#include "nnsys/g2d.h"
#include "../game/ov020_oam.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"
#include "../game/shared_scene.h"

#ifndef DB_OBJ_PALETTE
#define DB_OBJ_PALETTE(n) ((u16 *)(0x05000600 + (n) * PALETTE_SIZE))
#endif

extern int func_ov020_0225ca80(Ov020Dialog *dialog);
extern unsigned int Touch_IsHeld(void);
extern void func_ov020_022604cc(Ov020Point *out, Ov020DialogButton *button);
extern void func_ov020_0225a90c(Ov020Point *out, Ov020Dialog *dialog, int index);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

static inline int isPressed(Ov020DialogButton *button) {
    if (button->active && button->pressTicks) {
        return 1;
    }
    return 0;
}

static inline void setCursorSprite(Sprite *sprite, int x, int y, int tiles) {
    sprite->attr01 = ((x & 0x1ff) << 16) | ((y & 0xff) | 0x80000000);
    sprite->attr2 = tiles / 128 | 0x8000;
}

void func_ov020_0225a4b0(Ov020Dialog *dialog) {
    Sprite sprite;
    Ov020Point button;
    Ov020Point choice;
    Ov020Point centre;
    int frame;

    if (data_ov020_022806e8.unkA8 != 2) {
        return;
    }
    if (dialog->fade < 8) {
        return;
    }
    if (dialog->mode == 4) {
        int y = func_ov020_0225ca80(dialog) + dialog->row * 8;
        int x = data_ov020_0227fc6c.phase * 4 + 4;

        setCursorSprite(&sprite, x * 8, y, 0x8f00);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        if (dialog->selection >= 0 &&
                (!Touch_IsHeld() || dialog->buttons[dialog->selection].highlight)) {
            if (isPressed(&dialog->buttons[dialog->selection])) {
                frame = !(dialog->buttons[dialog->selection].pressTicks & 4);
            } else {
                frame = dialog->buttons[dialog->selection].highlight;
            }
            {
                Ov020Point position;

                func_ov020_022604cc(&position, &dialog->buttons[dialog->selection]);
                button = position;
            }
            {
                int y = button.y + func_ov020_0225ca80(dialog) - 16;
                int x = button.x - 16;

                setCursorSprite(&sprite, x, y, (frame + 1) * 0x200 + 0x8f00);
            }
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        }
    } else {
        switch (dialog->mode) {
        case 5:
        case 6:
        case 9:
            if (dialog->invalid) {
                break;
            }
            {
                Ov020Point position;

                func_ov020_0225a90c(&position, dialog, dialog->index);
                choice = position;
            }
            {
                int y = choice.y + func_ov020_0225ca80(dialog) - 16;
                int x = choice.x - 16;

                setCursorSprite(&sprite, x, y, 0x9f00);
            }
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
            if (dialog->total) {
                {
                    Ov020Point position;

                    func_ov020_0225a90c(&position, dialog, dialog->total - 1);
                    choice.x = position.x;
                    choice.y = position.y;
                }
                {
                    int y = choice.y + func_ov020_0225ca80(dialog) - 16;
                    int x = choice.x - 16;

                    sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
                }
                NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
            }
            break;
        case 11:
            return;
        }
        if (dialog->mode < 0 && dialog->cursor != 1) {
            return;
        }
        if (dialog->selection >= 0 &&
                (!Touch_IsHeld() || dialog->buttons[dialog->selection].highlight)) {
            {
                Ov020Point position;

                func_ov020_022604cc(&position, &dialog->buttons[dialog->selection]);
                centre = position;
            }
            {
                int y = centre.y + func_ov020_0225ca80(dialog) - 16;
                int x = centre.x - 24;

                sprite.attr01 = ((x & 0x1ff) << 16) | ((y & 0xff) | 0xc0004000);
                sprite.attr2 = 0x8f00 / 128 | 0x8000;
            }
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        }
    }
    {
        u16 palette[16];
        int level = (gSharedState.frame & 0x1f) - 16;
        int i;

        if (level < 0) {
            level = -level;
        }
        level = 0x100 - level * 16;
        for (i = 0; i < 16; i++) {
            int color = dialog->cursorPalette[i];
            int red = color & 0x1f;
            int green = (color & 0x3e0) >> 5;
            int blue = (color & 0x7c00) >> 10;

            red = ((red - 0x1f) * level >> 8) + 0x1f;
            green = ((green - 0x1f) * level >> 8) + 0x1f;
            blue = ((blue - 0x1f) * level >> 8) + 0x1f;
            palette[i] = red | (green << 5) | (blue << 10);
        }
        MIi_CpuCopyFast(palette, DB_OBJ_PALETTE(8), sizeof(palette));
    }
}
