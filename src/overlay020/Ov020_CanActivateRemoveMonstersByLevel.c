typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int func_ov020_021c9d34(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountMonstersInGrave(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c60(int player, int slot);

int Ov020_CanActivateRemoveMonstersByLevel(Ov020Effect *effect, Ov020Effect *previous) {
    int removable;
    int player;
    int slot;

    if (func_ov020_021c9d34(effect->player) != 0) {
        if (Ov020_SlotHasEffect(effect->player, 0xb, 0x14a0) != 0) {
            removable = Ov020_CountMonsters(effect->player);
        } else {
            removable = Ov020_CountMonstersInGrave(effect->player);
        }
        if (removable != 0) {
            for (player = 0; player < 2; player++) {
                for (slot = 0; slot < 5; slot++) {
                    u16 id = func_ov020_021ca8b8(player, slot)->id;
                    int level = func_ov020_021c6c60(player, slot);

                    if (func_ov020_021ca8b8(player, slot)->unkC != 0 && id != 0 && level != 0
                            && level <= removable) {
                        return 2;
                    }
                }
            }
        }
    }
    return effect->category == 3 ? 0 : 3;
}
