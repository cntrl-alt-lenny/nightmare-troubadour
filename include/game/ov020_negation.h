#ifndef GAME_OV020_NEGATION_H_
#define GAME_OV020_NEGATION_H_

/* What is negated on the field. The arrays are indexed by the player whose cards are negated. */
struct NegationFlags {
    int trapsNegated[2];            /* 1: all Traps; 2: all but Royal Decree */
    int spellsNegated[2];
    char unk10[0xc];
    int continuousTrapsNegated;
    int continuousSpellsNegated;
    int fieldSpellsNegated;
    int equipsNegated;
    int unk2c;
};

void func_ov020_021ee6d4(struct NegationFlags *state);

#endif
