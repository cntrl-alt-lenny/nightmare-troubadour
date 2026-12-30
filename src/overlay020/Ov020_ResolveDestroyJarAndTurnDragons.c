typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern int func_ov020_021c6c50(int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);

int Ov020_ResolveDestroyJarAndTurnDragons(Ov020Effect *effect) {
    int side;
    int slot;
    int mask;
    int i;
    int player;

    if (effect->unk4_2) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        mask = 0;
        for (side = 0; side < 2; side++) {
            for (slot = 5; slot < 10; slot++) {
                if (func_ov020_021ca8b8(side, slot)->unk0 == 0x10ef &&
                        func_ov020_021ca8b8(side, slot)->unkC != 0) {
                    mask |= 1 << (slot + side * 16);
                }
            }
        }
        Ov020_DestroySlots(effect, mask);
        return mask != 0 ? 0x7f : 1;
    case 0x7f:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.unk9b0 ^ i;
            for (slot = 0; slot < 5; slot++) {
                if (func_ov020_021ca8b8(player, slot)->unk0 != 0 &&
                        func_ov020_021ca8b8(player, slot)->unkC != 0 &&
                        func_ov020_021ca8b8(player, slot)->unk8 != 0 &&
                        func_ov020_021c6c50(player, slot) == 1) {
                    Ov020_TryChangePosition(effect, player, slot, 0, 0);
                }
            }
        }
        return 1;
    }
    return 0;
}
