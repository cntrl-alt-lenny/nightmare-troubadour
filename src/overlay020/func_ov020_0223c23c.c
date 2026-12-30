#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
    u16 unk70;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int Ov020_IsTargetPicked(void);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int func_ov020_0223c424(int player, int area, int index);

int func_ov020_0223c23c(int player, int excludeKey, int count) {
    switch (data_ov020_0228204c.requestState) {
    case 0:
        if (Ov020_CountTributableMonstersExcept(player, excludeKey) == 0) {
            return 1;
        }
        data_ov020_02282a4c.unk6e = count;
        data_ov020_02282a4c.unk70 = excludeKey;
        data_ov020_0228204c.requestState++;
        return 0;
    case 1:
        Ov020_ShowPrompt(player, 0x12);
        data_ov020_0228204c.requestState++;
        return 0;
    case 2:
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224dcf4(player, 1, func_ov020_0223c424);
        } else {
            func_ov020_0222c5a4(func_ov020_0223c424);
        }
        data_ov020_0228204c.requestState++;
        return 0;
    case 3:
        if (Ov020_IsTargetPicked() == 0) {
            data_ov020_0228204c.requestState = 1;
            return 0;
        }
        data_ov020_02282a4c.unk6c = (u8)data_ov020_0228204c.selectedPlayer |
                ((u8)(data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex) << 8);
        data_ov020_0228204c.requestState++;
        return 0;
    case 4:
        if (count != 0) {
            Ov020_TributeOwnSlot((u8)data_ov020_02282a4c.unk6c, (u8)(data_ov020_02282a4c.unk6c >> 8));
        }
        if (data_ov020_02282a4c.unk6e > 1) {
            data_ov020_02282a4c.unk6e--;
            data_ov020_0228204c.requestState = 2;
            return 0;
        }
        data_ov020_0228204c.requestState++;
        return 0;
    }
    return 1;
}
