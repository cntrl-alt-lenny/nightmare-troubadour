typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    unsigned int unk0 : 13;
    unsigned int unk0_13 : 19;
    int unk4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    unsigned int unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021f8cc4(Ov020Effect *effect) {
    return func_ov020_021ca8b8(effect->player, effect->slot)->unk8 == 0;
}
