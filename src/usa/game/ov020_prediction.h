#ifndef GAME_OV020_PREDICTION_H_
#define GAME_OV020_PREDICTION_H_

#include "game/ov020_areas.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

/* The AI copies all ten words when it keeps a candidate attack. */
typedef struct {
    int unk0, unk4, unk8, unkC;
    int unk10, unk14, unk18, unk1C;
    int unk20, unk24;
} Ov020AttackPrediction;

extern Ov020AttackPrediction data_ov020_0227d4b0;

typedef Ov020Slot Ov020MonsterRow[MONSTER_SLOTS];

int Ov020_AiChooseHandMonsterPosition(int player, int cardId, int faceUp, int defaultPosition);
int Ov020_AiCompareBoards(int player);
int func_ov020_0224545c(int player, int id, int faceUp, int specialSummon);
void Ov020_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly);
int Ov020_AiHasEquipTargetWithAtLeast1300Attack(Ov020Effect *effect, Ov020Effect *unusedPrevious);
void Ov020_AiSaveMonsterRows(void *backup, int unusedPlayer);
int func_ov020_02245dec(int player, int attack, int defense);

#endif /* GAME_OV020_PREDICTION_H_ */
