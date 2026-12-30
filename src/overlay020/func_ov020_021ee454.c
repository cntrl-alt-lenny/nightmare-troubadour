typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 8;
    u32 used : 1;
    u32 unk0_22 : 10;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

struct NegationFlags {
    int trapsNegated[2];
    int spellsNegated[2];
    int monsterEffectsNegated[2];
    int flipEffectsNegated;
    int continuousTrapsNegated;
    int continuousSpellsNegated;
    int fieldSpellsNegated;
    int equipsNegated;
    int defenceMonstersNegated;
};

extern void func_ov020_021ee6d4(struct NegationFlags *state);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsNegationException12D3Or147E(int card);
extern int Card_IsEffectMonster(int id);
extern int func_ov020_021c2c04(int player, int slot);
extern int func_0202b314(int id);
extern int func_ov020_021bea3c(int player, int slot);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int func_ov020_021bfe00(int player, int slot, int cardId);
extern void func_ov020_021d3e7c(int player, int slot, int disabled);

int func_ov020_021ee454(void) {
    struct NegationFlags state;
    int changed = 0;
    int player;
    int slot;

    func_ov020_021ee6d4(&state);
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            int id = func_ov020_021ca8b8(player, slot)->id;
            int negated = 0;
            if (id && func_ov020_021ca8b8(player, slot)->unkC
                && !((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1)
                && !Card_IsNegationException12D3Or147E(id)) {
                if (slot <= 4 && Card_IsEffectMonster(id)) {
                    if (state.monsterEffectsNegated[player]) negated = 1;
                    if (func_ov020_021c2c04(player, slot)) negated = 1;
                    if (func_ov020_021ca8b8(player, slot)->used) negated = 1;
                    if (state.defenceMonstersNegated && func_ov020_021ca8b8(player, slot)->unk8) negated = 1;
                    if (state.flipEffectsNegated && func_0202b314(id) == 1) negated = 1;
                }
                if (slot >= 5 || func_ov020_021bea3c(player, slot)) {
                    if (Card_GetType(id) == 0x17) {
                        if (state.trapsNegated[player] == 2 && id != 0x1302) {
                            negated = 1;
                        } else if (state.trapsNegated[player] == 1) {
                            negated = 1;
                        }
                        if (state.continuousTrapsNegated && Card_GetIcon(id) == 4) negated = 1;
                    } else {
                        if (state.spellsNegated[player]) negated = 1;
                        if (state.continuousSpellsNegated && Card_GetIcon(id) == 4) negated = 1;
                    }
                    if (state.equipsNegated && func_ov020_021bfe00(player, slot, id)) negated = 1;
                    if (state.fieldSpellsNegated && slot == 10) negated = 1;
                }
                if ((func_ov020_021ca8b8(player, slot)->unk14 >> 6) & 1) negated = 1;
            }
            if (negated != ((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1)) {
                func_ov020_021d3e7c(player, slot, negated);
                changed = 1;
            }
        }
    }
    return changed;
}
