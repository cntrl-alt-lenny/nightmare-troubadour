typedef unsigned int u32;
typedef struct Ov020Effect Ov020Effect;

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021e6388(Ov020Effect *effect, int player, int slot);
extern int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test);

int Ov020_CanActivateRevealOrCountEffectMonsters(Ov020Effect *effect) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            if (func_ov020_021ca8b8(player, slot)->unk0 != 0
                && func_ov020_021ca8b8(player, slot)->unkC == 0
                && func_ov020_021ca8b8(player, slot)->unk8 != 0) {
                return 1;
            }
        }
    }
    return Ov020_CountSlotsWhere(effect, func_ov020_021e6388) > 0;
}
