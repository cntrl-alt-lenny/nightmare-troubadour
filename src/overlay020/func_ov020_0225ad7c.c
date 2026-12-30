#include "game/scene2d.h"
#include "game/sprite_cell.h"
#include "game/ov020_position.h"
#include "game/ov020_dialog.h"
#include "nnsys/g2d.h"
#include <nitro/g2.h>
#include "game/ov020_board.h"
#include "game/ov020_oam.h"
#include "game/save.h"

extern Ov020SmallCardCache data_ov020_02282b80;

extern void func_ov020_0225c7b4(Ov020Dialog *dialog);
extern int func_ov020_02259378(Ov020SmallCardCache *cache, int cardId);
extern void func_ov020_022627e4(Ov020Point *out, Ov020DialogButton *button);
extern int func_ov020_0225ed84(Ov020Dialog *dialog);
extern void func_ov020_0225b4c8(Ov020Rewards *rewards);
extern u16 func_ov020_0223aeb8(void);
extern int func_ov020_02221924(void);
extern void func_ov020_0225bb3c(Ov020Dialog *dialog);
extern void func_ov020_022625c8(Ov020DialogButton *button);

static inline void setSprite(Sprite *sprite, u32 attr, int tile) {
    sprite->attr01 = attr;
    sprite->attr2 = tile;
}

static inline void setSpritePosition(Sprite *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void setSpriteTile(Sprite *sprite, int tile) {
    sprite->attr2 = (sprite->attr2 & ~0x3ff) | tile;
}

static inline void setSpriteAffine(Sprite *sprite, int affine) {
    sprite->attr01 = (affine << 25) | ((sprite->attr01 & 0xc1fffcff) | 0x100);
}

static inline void setBg2Offset(int x, int y) {
    REG_DB_BG2OFS = (x & 0x1ff) | (((u32)y << 16) & 0x1ff0000);
}

static inline void setBg3Offset(int x, int y) {
    REG_DB_BG3OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

static inline void setVisiblePlanes(int planes) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (planes << 8);
}

void func_ov020_0225ad7c(Ov020Dialog *dialog) {
    Sprite sprite;
    Ov020Point centre;
    Sprite panel;
    int i;
    int top;
    int planes;

    if (dialog->active == 0) {
        return;
    }
    func_ov020_0225c7b4(dialog);
    switch (dialog->mode) {
    case 7:
        if (dialog->fade >= 8) {
            u32 cards = dialog->unk8;

            setSprite(&sprite, 0x80002400, (u32)func_ov020_02259378(&data_ov020_02282b80, (u16)cards) >> 7);
            {
                Ov020Point position;

                func_ov020_022627e4(&position, &dialog->buttons[0]);
                centre = position;
            }
            {
                int y = centre.y + func_ov020_0225ed84(dialog) - 16;
                int x = centre.x - 16;

                setSpritePosition(&sprite, x, y);
            }
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
            {
                Ov020Point position;

                func_ov020_022627e4(&position, &dialog->buttons[1]);
                centre.x = position.x;
                centre.y = position.y;
            }
            {
                int y = centre.y + func_ov020_0225ed84(dialog) - 16;
                int x = centre.x - 16;
                int affine = gOv020_CardRotationAffines[1];

                setSpritePosition(&sprite, x, y);
                setSpriteAffine(&sprite, affine);
            }
            if ((u16)(cards >> 16) == 0) {
                setSpriteTile(&sprite, (u32)func_ov020_02259378(&data_ov020_02282b80, 0) >> 7);
            }
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        }
        break;
    case 3:
        if (dialog->fade >= 8) {
            int j;
            int spacing;
            int x;
            int i;

            setSprite(&panel, 0x80006400, 0x1000);
            spacing = dialog->count < 4 ? 0x40 : 0x2a;
            x = spacing * dialog->index + 0x20;
            setSpritePosition(&panel, x, func_ov020_0225ed84(dialog) + dialog->row * 8);
            setSpriteTile(&panel, 0x146);
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &panel, 1);
            setSpritePosition(&panel, x + 0x20, func_ov020_0225ed84(dialog) + dialog->row * 8);
            setSpriteTile(&panel, 0x14a);
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &panel, 1);
            for (i = dialog->index + 1; i < dialog->count; i++) {
                int x = i * spacing + 0x20;
                setSpritePosition(&panel, x, func_ov020_0225ed84(dialog) + dialog->row * 8);
                setSpriteTile(&panel, 0x13e);
                NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &panel, 1);
                setSpritePosition(&panel, x + 0x20, func_ov020_0225ed84(dialog) + dialog->row * 8);
                setSpriteTile(&panel, 0x142);
                NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &panel, 1);
            }
            for (j = dialog->index - 1; j >= 0; j--) {
                int x = j * spacing + 0x20;
                setSpritePosition(&panel, x, func_ov020_0225ed84(dialog) + dialog->row * 8);
                setSpriteTile(&panel, 0x13e);
                NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &panel, 1);
                setSpritePosition(&panel, x + 0x20, func_ov020_0225ed84(dialog) + dialog->row * 8);
                setSpriteTile(&panel, 0x142);
                NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &panel, 1);
            }
        }
        break;
    case 11:
        func_ov020_0225b4c8(&dialog->rewards);
        break;
    case 12:
        if (dialog->fade >= 8 && dialog->index != func_ov020_0223aeb8()) {
            dialog->index = func_ov020_0223aeb8();
            func_ov020_0225f06c(dialog, dialog->index);
        }
        break;
    case 32: {
        u32 column;
        int count = func_ov020_02221924();

        for (column = 0; column < dialog->unk8 - count; column++) {
            *(G2S_GetBG3ScrPtr() + column + 15) = dialog->unk108;
            *(G2S_GetBG3ScrPtr() + column + 47) = dialog->unk10a;
        }
        for (; column < dialog->unk8; column++) {
            *(G2S_GetBG3ScrPtr() + column + 15) = dialog->unk104;
            *(G2S_GetBG3ScrPtr() + column + 47) = dialog->unk106;
        }
        break;
    }
    }
    if (dialog->mode < 0) {
        func_ov020_0225bb3c(dialog);
    }
    for (i = 0; i < dialog->options; i++) {
        func_ov020_022625c8(&dialog->buttons[i]);
    }
    top = 88 - (dialog->height << 3) / 2;
    if (dialog->mode == 11) {
        setBg2Offset(-25, dialog->unk24 - 21);
        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 8, 0x3f, dialog->fade, 16 - dialog->fade);
    } else {
        setBg2Offset(0, -top);
        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 12, 0x3f, dialog->fade, 16 - dialog->fade);
    }
    if (dialog->mode == 32) {
        setBg3Offset(gSave.unk4_3 ? 0x30 : 0, -top);
    } else {
        setBg3Offset(0, -top);
    }
    planes = ((REG_DB_DISPCNT & 0x1f00) >> 8) & ~0xc;
    if (dialog->fade < 8) {
        setVisiblePlanes(planes | 8);
    } else {
        setVisiblePlanes(planes | 0xc);
    }
}
