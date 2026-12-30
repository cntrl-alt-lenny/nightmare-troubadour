#include "game/ov020_battle.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_command.h"
#include "game/ov020_duel.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_duel_link.h"
#include "game/ov020_list.h"
#include "game/ov020_records.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

void func_ov020_021b9914(void) {
    Ov020_ClearDuelBytes(&gOv020_Duel, sizeof(gOv020_Duel));
    Ov020_ClearDuelBytes(&gOv020_CardList, sizeof(gOv020_CardList));
    Ov020_ClearDuelBytes(&gOv020_CommandQueue, sizeof(gOv020_CommandQueue));
    Ov020_ClearDuelBytes(&data_ov020_0227f840, sizeof(data_ov020_0227f840));
    Ov020_ClearDuelBytes(&gOv020_Chain, sizeof(gOv020_Chain));
    Ov020_ClearDuelBytes(&gOv020_Battle, sizeof(gOv020_Battle));
    Ov020_ClearDuelBytes(&gOv020_DuelRecordCounters, sizeof(gOv020_DuelRecordCounters));
    Ov020_ClearDuelBytes(&data_ov020_0227f858, sizeof(data_ov020_0227f858));
    Ov020_ClearDuelBytes(&data_ov020_0227ff30, sizeof(data_ov020_0227ff30));
    if (gOv020_DuelInfo.playerType[0] == 2 || gOv020_DuelInfo.playerType[1] == 2) {
        data_ov020_0228204c.linked = 1;
    }
    gOv020_DuelInfo.winner = 0;
    gOv020_DuelInfo.result = 0;
}
