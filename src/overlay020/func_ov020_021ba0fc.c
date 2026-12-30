#include "game/ov020_duel.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x300];
    u32 unk300_0 : 5;
    u32 unk300_5 : 1;
    u32 unk300_6 : 26;
} Unk_0227ff30;

extern Unk_0227ff30 data_ov020_0227ff30;

extern int Ov020_IsAtEndOfStoredCommandsStub(void);
extern int Ov020_IsPromptBusy(void);
extern int Ov020_RunFieldSelectionScreen(void);
extern int func_ov020_02239144(void);
extern int func_ov020_02241628(void);
extern int func_ov020_021baf0c(void);
extern int func_ov020_021ddc38(void);
extern int func_ov020_022285e0(void);
extern int func_ov020_021ba614(void);
extern int func_ov020_0223883c(void);
extern int Ov020_RunTurnStep(void);

int func_ov020_021ba0fc(void) {
    int busy;
    int firstPlayerType = gOv020_DuelInfo.playerType[0];
    int turnPlayer = data_ov020_0228204c.turnPlayer;

    if (firstPlayerType == 3) {
        return Ov020_IsAtEndOfStoredCommandsStub();
    }
    if ((data_ov020_0228204c.linked != 0 && data_ov020_0227ff30.unk300_5)
            || gOv020_Duel.over != 0) {
        return 1;
    }

    busy = Ov020_IsPromptBusy();
    if (busy == 0) {
        busy = Ov020_RunFieldSelectionScreen();
    }
    if (busy == 0) {
        busy = func_ov020_02239144();
    }
    if (busy == 0) {
        busy = func_ov020_02241628();
    }
    if (busy == 0) {
        busy = func_ov020_021baf0c();
    }
    if (busy == 0) {
        busy = func_ov020_021ddc38();
    }
    if (busy == 0) {
        busy = func_ov020_022285e0();
    }

    data_ov020_0228204c.linkEnded = (busy == 0);
    if (busy != 0) {
        return 0;
    }
    if (func_ov020_021ba614() != 0) {
        return 1;
    }
    if (gOv020_PlayerTypes[turnPlayer] == 2) {
        func_ov020_0223883c();
    } else {
        Ov020_RunTurnStep();
    }
    return 0;
}
