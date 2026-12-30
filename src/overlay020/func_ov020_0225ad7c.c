typedef unsigned short u16;
typedef unsigned int u32;

#define REG_DISPCNT_SUB (*(volatile u32 *)0x04001000)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)
#define REG_DB_BLDCNT ((volatile u16 *)0x04001050)

typedef struct OamManager OamManager;
typedef struct Unk_02282b80 Unk_02282b80;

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
    u32 unk8;
    int unkC;
    int selection;
    int invalid;
    int unk18;
    int index;
    int unk20;
    int unk24;
    int row;
    int height;
    int fade;
    char pad34[0xd0];
    u16 unk104;
    u16 unk106;
    u16 unk108;
    u16 unk10a;
    char pad10c[0x78];
    int unk184;
    Ov020DialogButton buttons[3];
} Ov020Dialog;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

extern Unk_02282b80 data_ov020_02282b80;
extern OamManager gOv020_BoardOamManager;
extern int gOv020_CardRotationAffines[2];
extern Struct_02096fa8 data_02096fa8;

extern void func_ov020_0225c7b4(Ov020Dialog *dialog);
extern u32 func_ov020_02259378(Unk_02282b80 *arg0, int card);
extern void func_ov020_022627e4(Ov020Point *out, Ov020DialogButton *button);
extern int func_ov020_0225ed84(Ov020Dialog *dialog);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);
extern void func_ov020_0225b4c8(Ov020Dialog *dialog);
extern int func_ov020_0223aeb8(void);
extern void func_ov020_0225f06c(Ov020Dialog *dialog, int index);
extern int func_ov020_02221924(void);
extern int G2S_GetBG3ScrPtr(void);
extern void func_ov020_0225bb3c(Ov020Dialog *dialog);
extern void func_ov020_022625c8(Ov020DialogButton *button);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);

static inline void setSprite(Sprite *sprite, u32 attr, int tile) {
    sprite->attr = attr;
    sprite->tile = tile;
}

static inline void setSpritePosition(Sprite *sprite, int x, int y) {
    sprite->attr = (sprite->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void setSpriteTile(Sprite *sprite, int tile) {
    sprite->tile = (sprite->tile & ~0x3ff) | tile;
}

static inline void setSpriteAffine(Sprite *sprite, int affine) {
    sprite->attr = (affine << 25) | ((sprite->attr & 0xc1fffcff) | 0x100);
}

static inline void setBg2Offset(int x, int y) {
    REG_DB_BG2OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

static inline void setBg3Offset(int x, int y) {
    REG_DB_BG3OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

static inline void setVisiblePlanes(int planes) {
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | (planes << 8);
}

void func_ov020_0225ad7c(Ov020Dialog *dialog) {
    Sprite sprite;
    Ov020Point centre;
    Sprite panel;
    int i;
    int top;
    int planes;

    if (dialog->unk0 == 0) {
        return;
    }
    func_ov020_0225c7b4(dialog);
    switch (dialog->mode) {
    case 7:
        if (dialog->fade >= 8) {
            u32 cards = dialog->unk8;

            setSprite(&sprite, 0x80002400, func_ov020_02259378(&data_ov020_02282b80, (u16)cards) >> 7);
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
                setSpriteTile(&sprite, func_ov020_02259378(&data_ov020_02282b80, 0) >> 7);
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
            spacing = dialog->unk20 < 4 ? 0x40 : 0x2a;
            x = spacing * dialog->index + 0x20;
            setSpritePosition(&panel, x, func_ov020_0225ed84(dialog) + dialog->row * 8);
            setSpriteTile(&panel, 0x146);
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &panel, 1);
            setSpritePosition(&panel, x + 0x20, func_ov020_0225ed84(dialog) + dialog->row * 8);
            setSpriteTile(&panel, 0x14a);
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &panel, 1);
            for (i = dialog->index + 1; i < dialog->unk20; i++) {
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
        func_ov020_0225b4c8(dialog);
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
            *((u16 *)G2S_GetBG3ScrPtr() + column + 15) = dialog->unk108;
            *((u16 *)G2S_GetBG3ScrPtr() + column + 47) = dialog->unk10a;
        }
        for (; column < dialog->unk8; column++) {
            *((u16 *)G2S_GetBG3ScrPtr() + column + 15) = dialog->unk104;
            *((u16 *)G2S_GetBG3ScrPtr() + column + 47) = dialog->unk106;
        }
        break;
    }
    }
    if (dialog->mode < 0) {
        func_ov020_0225bb3c(dialog);
    }
    for (i = 0; i < dialog->unk184; i++) {
        func_ov020_022625c8(&dialog->buttons[i]);
    }
    top = 88 - (dialog->height << 3) / 2;
    if (dialog->mode == 11) {
        setBg2Offset(-25, dialog->unk24 - 21);
        G2x_SetBlendAlpha_(REG_DB_BLDCNT, 8, 0x3f, dialog->fade, 16 - dialog->fade);
    } else {
        setBg2Offset(0, -top);
        G2x_SetBlendAlpha_(REG_DB_BLDCNT, 12, 0x3f, dialog->fade, 16 - dialog->fade);
    }
    if (dialog->mode == 32) {
        setBg3Offset(data_02096fa8.unk4_3 ? 0x30 : 0, -top);
    } else {
        setBg3Offset(0, -top);
    }
    planes = ((REG_DISPCNT_SUB & 0x1f00) >> 8) & ~0xc;
    if (dialog->fade < 8) {
        setVisiblePlanes(planes | 8);
    } else {
        setVisiblePlanes(planes | 0xc);
    }
}
