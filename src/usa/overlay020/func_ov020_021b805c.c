#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_duel_link.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_IsAtEndOfStoredCommandsStub(void);
extern int Ov020_IsPromptBusy(void);
extern int Ov020_RunFieldSelectionScreen(void);
extern int func_ov020_02236fe4(void);
extern int func_ov020_0223f4c8(void);
extern int func_ov020_021b8e6c(void);
extern int func_ov020_021dbb7c(void);
extern int func_ov020_02226480(void);
extern int func_ov020_021b8574(void);
extern int func_ov020_022366dc(void);
extern int Ov020_RunTurnStep(void);

int func_ov020_021b805c(void) {
    int busy;
    int firstPlayerType = gOv020_DuelInfo.playerType[0];
    int turnPlayer = data_ov020_0227fc6c.turnPlayer;

    if (firstPlayerType == 3) {
        return Ov020_IsAtEndOfStoredCommandsStub();
    }
    if ((data_ov020_0227fc6c.linked != 0 && data_ov020_0227db50.reply.unk300_5)
            || gOv020_Duel.over != 0) {
        return 1;
    }

    busy = Ov020_IsPromptBusy();
    if (busy == 0) {
        busy = Ov020_RunFieldSelectionScreen();
    }
    if (busy == 0) {
        busy = func_ov020_02236fe4();
    }
    if (busy == 0) {
        busy = func_ov020_0223f4c8();
    }
    if (busy == 0) {
        busy = func_ov020_021b8e6c();
    }
    if (busy == 0) {
        busy = func_ov020_021dbb7c();
    }
    if (busy == 0) {
        busy = func_ov020_02226480();
    }

    data_ov020_0227fc6c.linkEnded = (busy == 0);
    if (busy != 0) {
        return 0;
    }
    if (func_ov020_021b8574() != 0) {
        return 1;
    }
    if (gOv020_PlayerTypes[turnPlayer] == 2) {
        func_ov020_022366dc();
    } else {
        Ov020_RunTurnStep();
    }
    return 0;
}
