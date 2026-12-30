#include "game/ov020_command.h"
#include "game/ov020_duel.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    int value;
    u8 pad4[0x7cc - 4];
} UnkPlayerField;

typedef struct {
    u8 pad0[0x300];
    unsigned int unk300_0 : 5;
    unsigned int unk300_5 : 1;
    unsigned int unk300_6 : 26;
} Unk_0227ff30;

extern UnkPlayerField data_ov020_02281070[];
extern UnkPlayerField data_ov020_02281074[];
extern UnkPlayerField data_ov020_02281080[];
extern Unk_0227ff30 data_ov020_0227ff30;

extern int Ov020_IsPromptBusy(void);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_SendShortLinkMessage(int message, int first, int second, int third);
extern int Ov020_ShowResultPrompt(void);

int func_ov020_021ba31c(void) {
    int player = gOv020_DuelInfo.localPlayer;

    if (Ov020_IsPromptBusy()) {
        return 0;
    }
    switch (data_ov020_0228204c.stepState) {
    case 0:
        if (data_ov020_0228204c.linked != 0 &&
                data_ov020_0228204c.turnPlayer == (gOv020_DuelInfo.localPlayer ^ 1)) {
            data_ov020_0228204c.stepState = 2;
            return 0;
        }
        if (gOv020_Duel.players[0].unk24 != 0 || gOv020_Duel.players[1].unk24 != 0) {
            Ov020_QueueCommand(
                    ((data_ov020_02281070[player & 1].value ? player : 1 - player) ? 0x8000 : 0) | 6,
                    0, 0, 0);
        }
        if (gOv020_Duel.players[0].unk28 != 0 || gOv020_Duel.players[1].unk28 != 0) {
            Ov020_QueueCommand(
                    ((data_ov020_02281074[player & 1].value ? player : 1 - player) ? 0x8000 : 0) | 7,
                    0, 0, 0);
        }
        if (gOv020_Duel.players[0].unk30[1] != 0 || gOv020_Duel.players[1].unk30[1] != 0) {
            Ov020_QueueCommand(
                    ((data_ov020_02281080[player & 1].value ? player : 1 - player) ? 0x8000 : 0) | 8,
                    0, 0, 0);
        }
        gOv020_DuelInfo.winner = data_ov020_0228204c.winner;
        Ov020_QueueCommand((player ? 0x8000 : 0) | 5, data_ov020_0228204c.winner,
                gOv020_Duel.players[0].unk24 | (gOv020_Duel.players[0].unk28 << 1) |
                        (gOv020_Duel.players[0].unk30[0] << 2) | (gOv020_Duel.players[0].unk30[1] << 3),
                gOv020_Duel.players[1].unk24 | (gOv020_Duel.players[1].unk28 << 1) |
                        (gOv020_Duel.players[1].unk30[0] << 2) | (gOv020_Duel.players[1].unk30[1] << 3));
        data_ov020_0228204c.stepState++;
        break;
    case 1:
        if (gOv020_CommandQueue.count == 0) {
            if (data_ov020_0228204c.linked != 0) {
                Ov020_SendShortLinkMessage(2, (u16)data_ov020_0228204c.winner, 0, 0);
            }
            if (gOv020_PlayerTypes[player] != 1) {
                Ov020_ShowResultPrompt();
            }
            data_ov020_0228204c.stepState++;
        }
        break;
    case 2:
        if (data_ov020_0228204c.linked == 0 || data_ov020_0227ff30.unk300_5) {
            return 1;
        }
        break;
    }
    return 0;
}
