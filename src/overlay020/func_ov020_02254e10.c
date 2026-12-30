typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_PassesRevivalMarkCheck(Ov020CardWord *card);
extern int func_ov020_02218e3c(int fusionId);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int func_ov020_02254e10(Ov020Effect *effect) {
    int i;
    int materialCount;

    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        if (Ov020_EffectFitsSlot(effect, effect->player, i) != 0 &&
            Ov020_PassesRevivalMarkCheck(&func_ov020_021ca8b8(effect->player, i)->card) != 0) {
            if (((func_ov020_021ca8b8(effect->player, i)->unk14 >> 21) & 1) +
                ((func_ov020_021ca8b8(effect->player, i)->unk14 >> 22) & 1)) {
                materialCount =
                    func_ov020_02218e3c((u16)func_ov020_021ca8b8(effect->player, i)->card.id);
                if (Ov020_CountFreeMonsterZones(effect->player) + 1 < materialCount) {
                    if (materialCount ==
                        Ov020_CountListableCards(effect->player, effect->id,
                                                 (u16)((u8)effect->player | ((u8)i << 8)))) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
