#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern int gOv020_PlayerTypes[];
extern Ov020_02280274 data_ov020_02280274;
extern Ov020DuelView data_ov020_0228204c;

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int Ov020_StartOptionalPaymentExceptStandby(Ov020Effect *effect, Ov020Effect *arg) {
    char text[0x100];

    if (effect->event == 2) {
        return 1;
    }
    switch (data_ov020_02280274.startState) {
    case 0:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 1;
        } else {
            Ov020_FormatText(text, 0xe4, Card_GetName(0x11cf));
            Ov020_AskYesNo((int)text);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult == 0) {
            return -1;
        }
        Ov020_QueueLoseLifePointsAsCost(effect->player, 500);
        return 1;
    default:
        return 1;
    }
}
