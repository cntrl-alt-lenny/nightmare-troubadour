typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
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
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern void func_ov020_021b8a00(int player, int text);
extern int func_ov020_021e6610(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0224e1c8(int player, int id, int (*fits)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int func_ov020_021c6474(int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int func_ov020_021da6f8(u32 mask);

int Ov020_StartElementalBurst(Ov020Effect *effect) {
    int player;
    int slot;

    switch (data_ov020_02280274.unk4ac) {
    case 0:
        effect->unk8 = 0;
        effect->unkA = 0;
        func_ov020_021b8a00(effect->player, 0x12);
        data_ov020_02280274.unk4ac++;
        return 0;
    case 1:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, func_ov020_021e6610);
        } else {
            /* The callee keeps the address of the check as an int. */
            func_ov020_0222c53c(func_ov020_021e6610);
        }
        data_ov020_02280274.unk4ac++;
        return 0;
    case 2:
        if (func_ov020_0222c4dc() != 0) {
            player = data_ov020_0228204c.unkA2C;
            slot = data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34;
            if (func_ov020_021c4a40(player, slot, 0x18c7) != 0) {
                effect->unkA++;
            } else {
                effect->unk8 |= 1 << func_ov020_021c6474(player, slot);
            }
            Ov020_TributeOwnSlot(player, slot);
            if (effect->unkA + func_ov020_021da6f8(effect->unk8) >= 4) {
                return 1;
            }
        }
        data_ov020_02280274.unk4ac--;
        return 0;
    }
    return 0;
}
