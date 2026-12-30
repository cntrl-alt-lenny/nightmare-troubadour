typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveCurseOfFiend(Ov020Effect *effect) {
    int player, side, slot;

    if (effect->effectNegated) {
        return 0;
    }
    for (side = 0; side < 2; side++) {
        player = side ? 1 - effect->player : effect->player;
        for (slot = 0; slot < 5; slot++) {
            if (func_ov020_021ca8b8(player, slot)->id != 0) {
                if (Ov020_TryChangePosition(effect, player, slot,
                        func_ov020_021ca8b8(player, slot)->unk8 != 0 &&
                        func_ov020_021ca8b8(player, slot)->unkC == 0 ? 1 : 0, 1) != 0) {
                    func_ov020_021da788(player, slot, 0x14, 1);
                }
            }
        }
    }
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    return 0;
}
