typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int a, int b);

int func_ov020_021f8cc4(Ov020Effect *effect) {
    return func_ov020_021ca8b8(effect->player, effect->slot)->unk8 == 0;
}
