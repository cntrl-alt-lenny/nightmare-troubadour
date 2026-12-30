typedef unsigned int u32;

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

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    char pad0[0xf9c];
    u32 unkF9C;
} Unk_0228104c;

extern Unk_0228104c data_ov020_0228104c;

extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountActiveCards(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c2c04(int player, int slot);
extern int func_ov020_021bce70(int player, int slot, int sourceId);
extern int Ov020_CountFaceUpCardsOf(int player, int id);

void func_ov020_021ee6d4(struct NegationFlags *state) {
    int player;
    int other;
    int slot;
    int id;

    state->flipEffectsNegated = 0;
    state->trapsNegated[0] = Ov020_SlotHasEffectValue(0, 11, 0x1679, 2) |
        Ov020_SlotHasEffect(1, 11, 0x1840);
    state->trapsNegated[1] = Ov020_SlotHasEffectValue(1, 11, 0x1679, 2) |
        Ov020_SlotHasEffect(0, 11, 0x1840);
    state->spellsNegated[0] = Ov020_SlotHasEffectValue(0, 11, 0x1679, 2);
    state->spellsNegated[1] = Ov020_SlotHasEffectValue(1, 11, 0x1679, 2);
    state->monsterEffectsNegated[0] = Ov020_SlotHasEffectValue(0, 11, 0x1679, 1);
    state->monsterEffectsNegated[1] = Ov020_SlotHasEffectValue(1, 11, 0x1679, 1);
    state->continuousTrapsNegated = Ov020_SlotHasEffect(0, 11, 0x1351);
    state->continuousSpellsNegated = Ov020_SlotHasEffect(0, 11, 0x1350);
    state->fieldSpellsNegated = Ov020_SlotHasEffect(0, 11, 0x134f);
    state->equipsNegated = Ov020_SlotHasEffect(0, 11, 0x134e);
    state->defenceMonstersNegated = Ov020_SlotHasEffect(0, 11, 0x12bf);
    if (Ov020_CountActiveCards(0x166c)) {
        state->monsterEffectsNegated[0] = state->monsterEffectsNegated[1] = 1;
    }
    for (player = 0; player < 2; player++) {
        if (state->monsterEffectsNegated[player]) continue;
        other = 1 - player;
        for (slot = 0; slot <= 4; slot++) {
            id = func_ov020_021ca8b8(player, slot)->id;
            if (id && func_ov020_021ca8b8(player, slot)->unkC &&
                    !((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &&
                    !(data_ov020_0228104c.unkF9C & (1 << (slot + player * 16))) &&
                    !(state->defenceMonstersNegated && func_ov020_021ca8b8(player, slot)->unk8) &&
                    !func_ov020_021c2c04(player, slot)) {
                switch (id) {
                case 0x1296:
                    if (func_ov020_021bce70(player, slot, 0x12d3)) {
                        state->trapsNegated[other] = 1;
                    } else {
                        state->trapsNegated[0] = state->trapsNegated[1] = 1;
                    }
                    break;
                case 0x15da:
                    state->spellsNegated[0] = state->spellsNegated[1] = 1;
                    break;
                }
            }
        }
    }
    if (state->continuousTrapsNegated) return;
    for (player = 0; player < 2; player++) {
        if (!state->trapsNegated[player] && Ov020_CountFaceUpCardsOf(player, 0x1302)) {
            if (!state->trapsNegated[0]) state->trapsNegated[0] = 2;
            if (!state->trapsNegated[1]) state->trapsNegated[1] = 2;
        }
    }
    for (player = 0; player < 2; player++) {
        if (!state->trapsNegated[player]) {
            if (Ov020_CountFaceUpCardsOf(player, 0x1360)) {
                state->spellsNegated[0] = state->spellsNegated[1] = 1;
            }
            if (Ov020_CountFaceUpCardsOf(player, 0x1495)) state->equipsNegated = 1;
            if (Ov020_CountFaceUpCardsOf(player, 0x148e)) state->flipEffectsNegated = 1;
        }
    }
}
