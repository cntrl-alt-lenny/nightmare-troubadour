#include "../game/ov020_events.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

typedef struct {
    u32 unk0;
    u32 unk4;
} Unk_0227c648;

typedef struct {
    int unk0;
    int unk4;
} Unk_0227c64c;

extern Unk_0227c648 data_ov020_0227a024[];
extern Unk_0227c64c data_ov020_0227a028[];

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int func_ov020_02232130(int player) {
    char text[0x100];
    u32 id;
    u32 packed;
    u32 i = data_ov020_0227f9cc.scanIndex;

    if (i < 5) {
        if (i < 5) {
            packed = (((u32)player << 31) & 0x80000000) | 0xa500000;
            do {
                id = data_ov020_0227a024[i].unk0;
                if (Ov020_CheckPackedEffectActivation(packed | (id & 0xffff), 0, 0) != 0) {
                    if (gOv020_PlayerTypes[player] != 1 && data_ov020_0227a028[i].unk0 != 0) {
                        Ov020_FormatText(text, 0xfa, Card_GetName(id));
                        Ov020_AskYesNo(Ov020_TextMessage(text));
                    } else {
                        data_ov020_0227f9cc.dialogResult = 1;
                    }
                    data_ov020_0227f9cc.scanIndex += 5;
                    return 0;
                }
                i = data_ov020_0227f9cc.scanIndex + 1;
                data_ov020_0227f9cc.scanIndex = i;
            } while (i < 5);
        }
    } else {
        u32 index = i - 5;
        if (data_ov020_0227f9cc.dialogResult != 0) {
            func_ov020_021de258((((u32)player << 31) & 0x80000000) | 0xa500000 |
                                    (data_ov020_0227a024[index].unk0 & 0xffff),
                                0, 0);
        } else {
            Ov020_QueueRemoveSlotEffect(player, 0xb, data_ov020_0227a024[index].unk0, 0);
            data_ov020_0227f9cc.scanIndex++;
        }
        data_ov020_0227f9cc.scanIndex -= 5;
        return data_ov020_0227f9cc.scanIndex >= 5;
    }
    return 1;
}
