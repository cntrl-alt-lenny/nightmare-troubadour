typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct OamManager OamManager;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    char pad20[4];
    u8 unk24;
    char pad25[7];
    int unk2c;
    int unk30;
    int unk34;
    char pad38[4];
    int unk3c;
    int unk40;
    int unk44;
} Ov020Slider;

extern OamManager gOv020_BoardOamManager;

extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);

void func_ov020_0225c588(Ov020Slider *slider) {
    Sprite sprite;

    if (!slider->unk24) {
        return;
    }
    sprite.attr = 0x80006400;
    sprite.tile = 0x5000;
    {
        int y = slider->unk8 + 4;
        int offset;
        int x;

        if (slider->unk14 == 3) {
            offset = slider->unk18;
        } else {
            offset = ((slider->unk34 - slider->unk30) * (slider->unk3c - slider->unk40) +
                      (slider->unk44 - slider->unk40) / 2) / (slider->unk44 - slider->unk40);
        }
        x = slider->unk4 + slider->unk2c;
        x = x + offset - 1;
        sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
    }
    sprite.tile = (sprite.tile & ~0x3ff) | ((0xe180 + (slider->unk1c != -1) * 0x200) / 128);
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    {
        int y = slider->unk8 + 4;
        int x = slider->unk4;

        sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
    }
    sprite.tile = (sprite.tile & ~0x3ff) | ((0xe580 + (slider->unk10 == -1) * 0x200) / 128);
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    {
        int y = slider->unk8 + 4;
        int x = slider->unk34 + (slider->unk4 + slider->unk2c) - 2;

        sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
    }
    sprite.tile = (sprite.tile & ~0x3ff) | ((0xe980 + (slider->unk10 == 1) * 0x200) / 128);
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
}
