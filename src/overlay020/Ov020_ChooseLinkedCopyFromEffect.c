#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020EffectView;

extern Ov020_02280274 data_ov020_02280274;
extern Ov020DuelView data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);

int Ov020_ChooseLinkedCopyFromEffect(Ov020EffectView *effect) {
    char text[0x100];
    int copy;
    int id;
    u32 found;

    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        copy = Ov020_GetSlotEffectValue(effect->player, 0xb, 0x1415);
        if (copy >= 0) {
            found = Ov020_FindCard(copy);
            id = ((Ov020CardWord *)Ov020_GetCardWord((u8)found, (u8)((u16)found >> 8), (u16)(found >> 16)))->id;
            Ov020_AppendEffectChoice((Ov020Effect *)effect, (u16)copy);
            Ov020_QueueRemoveSlotEffect(effect->player, 0xb, effect->id, 0);
        } else {
            return -1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 1;
        } else {
            Ov020_FormatText(text, 0x35, Card_GetName(id));
            Ov020_AskYesNo((int)text);
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult != 0) {
            return 1;
        }
        return -1;
    default:
        return 1;
    }
}
