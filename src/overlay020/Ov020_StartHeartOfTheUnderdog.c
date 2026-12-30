#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Ov020EffectView;

extern Ov020_02280274 data_ov020_02280274;
extern Ov020_02280764 data_ov020_02280764[];
extern int gOv020_PlayerTypes[];
extern Ov020DuelView data_ov020_0228204c;
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
extern int func_ov020_0222b798(Ov020EffectView *effect, Ov020EffectView *previous);
extern int func_ov020_021bdbe4(int copy);
extern int Card_GetFrame(int id);
extern int func_ov020_021bdc34(int player, int copy);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_021daea0(int player, int copy);

int Ov020_StartHeartOfTheUnderdog(Ov020EffectView *effect, Ov020EffectView *previous) {
    char text[0x100];
    u32 i;
    Ov020_02280764 *detail;

    switch (data_ov020_02280274.startState) {
    case 0:
        func_ov020_021da788(effect->player, effect->slot, 4, 0);
        if (func_ov020_0222b798(effect, previous) == 0) {
            return -1;
        }
        for (i = 0; i < data_ov020_02280274.unk4C8; i++) {
            if (data_ov020_02280274.unk4D0[i] == 0x19) {
                detail = &data_ov020_02280764[i];
                if (detail->player == effect->player && Card_GetFrame(func_ov020_021bdbe4(detail->copy)) == 0 &&
                    func_ov020_021bdc34(effect->player, detail->copy) >= 0) {
                    effect->unk8 = detail->copy;
                    data_ov020_02280274.startState++;
                    return 0;
                }
            }
        }
        return -1;
    case 1:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 1;
        } else {
            Ov020_FormatText(text, 0xfa, Card_GetName(effect->id));
            Ov020_AskYesNo((int)text);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 2:
        if (data_ov020_0228204c.dialogResult == 0) {
            return -1;
        }
        func_ov020_021daea0(effect->player, effect->unk8);
        data_ov020_02280274.startState++;
        return 0;
    }
    return 1;
}
