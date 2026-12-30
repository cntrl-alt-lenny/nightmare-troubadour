typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TextState TextState;

struct TextState {
    char pad0[8];
    int unk8;
    int unkc;
    char pad10[0xc];
    u32 unk1c_0 : 8;
    u32 unk1c_8 : 8;
    u32 unk1c_16 : 9;
    u32 unk1c_25 : 7;
    u32 unk20_0 : 9;
    u32 unk20_9 : 9;
    u32 unk20_18 : 4;
    u32 unk20_22 : 10;
    char pad24[4];
    char *unk28;
    void *unk2c;
    void (*unk30)(TextState *text, char *str, void *tiles, int x, int y, int size);
};

int func_02000b40(TextState *text) {
    if (text->unk28 == 0) {
        return 1;
    }
    if (text->unk1c_8-- == 0) {
        text->unk1c_8 = text->unk1c_0;
        if (text->unk30 != 0) {
            text->unk30(text, text->unk28, text->unk2c, text->unk1c_16, text->unkc, text->unk20_18);
            text->unk20_0 = text->unk8 - text->unk1c_16;
        }
    }
    return *text->unk28 == 0;
}
