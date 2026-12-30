typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int unk4ac;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0224e1c8(int player, int card, int filter);
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern int func_ov020_021d7510(Ov020Effect *effect, int mask);

int Ov020_StartCathedralOfNobles(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4ac) {
    case 0:
        func_ov020_021b8a00(effect->player, 0x3a);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, (int)Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        data_ov020_02280274.unk4ac++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc()) {
            data_ov020_02280274.unk4ac++;
            return 0;
        }
        data_ov020_02280274.unk4ac--;
        return 0;
    case 2: {
        int player = data_ov020_0228204c.unkA2C;
        int slot = data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34;

        func_ov020_021d7510(effect, (1 << (slot + (player << 4)))
                | (1 << (effect->slot + (effect->player << 4))));
        return 1;
    }
    }
    return 1;
}
