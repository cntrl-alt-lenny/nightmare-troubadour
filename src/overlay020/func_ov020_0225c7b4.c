typedef unsigned short u16;
typedef unsigned int u32;

typedef struct OamManager OamManager;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    int x;
    int y;
} Ov020Point;

typedef struct {
    int active;
    int highlight;
    int unk8;
    int x;
    int y;
    int unk14;
    int pressTicks;
    int unk1c;
} Ov020DialogButton;

typedef struct {
    int unk0;
    int mode;
    char pad8[8];
    int selection;
    int invalid;
    int unk18;
    int index;
    char pad20[8];
    int row;
    int height;
    int fade;
    char pad34[8];
    int total;
    char pad40[0x10];
    int cursor;
    char pad54[0x10];
    u16 cursorPalette[16];
    char pad84[0x104];
    Ov020DialogButton buttons[3];
} Ov020Dialog;

typedef struct {
    char pad0[0xa8];
    int unkA8;
} Unk_02282ac8;

typedef struct {
    char pad0[0x9b8];
    int unk9B8;
} Unk_0228204c;

typedef struct {
    char pad0[0x2c];
    u32 unk2c;
} Struct_02094160;

extern Unk_02282ac8 data_ov020_02282ac8;
extern Unk_0228204c data_ov020_0228204c;
extern OamManager gOv020_BoardOamManager;
extern Struct_02094160 gSharedState;

extern int func_ov020_0225ed84(Ov020Dialog *dialog);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);
extern unsigned int Touch_IsHeld(void);
extern void func_ov020_022627e4(Ov020Point *out, Ov020DialogButton *button);
extern void func_ov020_0225cc10(Ov020Point *out, Ov020Dialog *dialog, int index);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

static inline int isPressed(Ov020DialogButton *button) {
    if (button->active && button->pressTicks) {
        return 1;
    }
    return 0;
}

static inline void setCursorSprite(Sprite *sprite, int x, int y, int tiles) {
    sprite->attr = ((x & 0x1ff) << 16) | ((y & 0xff) | 0x80000000);
    sprite->tile = tiles / 128 | 0x8000;
}

void func_ov020_0225c7b4(Ov020Dialog *dialog) {
    Sprite sprite;
    Ov020Point button;
    Ov020Point choice;
    Ov020Point centre;
    int frame;

    if (data_ov020_02282ac8.unkA8 != 2) {
        return;
    }
    if (dialog->fade < 8) {
        return;
    }
    if (dialog->mode == 4) {
        int y = func_ov020_0225ed84(dialog) + dialog->row * 8;
        int x = data_ov020_0228204c.unk9B8 * 4 + 4;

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

                func_ov020_022627e4(&position, &dialog->buttons[dialog->selection]);
                button = position;
            }
            {
                int y = button.y + func_ov020_0225ed84(dialog) - 16;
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

                func_ov020_0225cc10(&position, dialog, dialog->index);
                choice = position;
            }
            {
                int y = choice.y + func_ov020_0225ed84(dialog) - 16;
                int x = choice.x - 16;

                setCursorSprite(&sprite, x, y, 0x9f00);
            }
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
            if (dialog->total) {
                {
                    Ov020Point position;

                    func_ov020_0225cc10(&position, dialog, dialog->total - 1);
                    choice.x = position.x;
                    choice.y = position.y;
                }
                {
                    int y = choice.y + func_ov020_0225ed84(dialog) - 16;
                    int x = choice.x - 16;

                    sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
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

                func_ov020_022627e4(&position, &dialog->buttons[dialog->selection]);
                centre = position;
            }
            {
                int y = centre.y + func_ov020_0225ed84(dialog) - 16;
                int x = centre.x - 24;

                sprite.attr = ((x & 0x1ff) << 16) | ((y & 0xff) | 0xc0004000);
                sprite.tile = 0x8f00 / 128 | 0x8000;
            }
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        }
    }
    {
        u16 palette[16];
        int level = (gSharedState.unk2c & 0x1f) - 16;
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
        MIi_CpuCopyFast(palette, (void *)0x5000700, sizeof(palette));
    }
}
