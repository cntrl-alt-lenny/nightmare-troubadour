#include "../game/ov020_duel_labels.h"
#include "../game/ov020_prediction.h"

extern void Ov020_CopyDuelBytes(void *destination, const void *source, unsigned int size);

void Ov020_AiSaveMonsterRows(void *backup, int unusedPlayer) {
    Ov020_CopyDuelBytes(backup, gOv020_Duel_Slots, sizeof(Ov020MonsterRow));
    Ov020_CopyDuelBytes((char *)backup + sizeof(Ov020MonsterRow), gOv020_Duel_Player1Monsters,
            sizeof(Ov020MonsterRow));
}
