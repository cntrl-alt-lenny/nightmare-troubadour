typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

extern UnkState data_ov020_02280274;

extern void func_ov020_021d595c(int player, int slot, u16 id, int opposing);
extern void func_ov020_021d4470(int player, u32 mask);

int Ov020_ResolveSetSelfAndShuffleMonsters(Ov020Effect *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        func_ov020_021d595c(effect->player, effect->slot, effect->id, 0);
        return 0x7f;
    case 0x7f:
        func_ov020_021d4470(effect->player, 0x1f);
        return 0;
    }
    return 0;
}
