#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern Ov020_02282a4c data_ov020_02282a4c;
extern int gOv020_PlayerTypes[];
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int func_ov020_0222c4dc(void);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int func_ov020_0223c424(int player, int area, int index);

int func_ov020_0223c23c(int player, int excludeKey, int count) {
    switch (data_ov020_0228204c.unka58) {
    case 0:
        if (Ov020_CountTributableMonstersExcept(player, excludeKey) == 0) {
            return 1;
        }
        data_ov020_02282a4c.unk6E = count;
        data_ov020_02282a4c.unk70 = excludeKey;
        data_ov020_0228204c.unka58++;
        return 0;
    case 1:
        func_ov020_021b8a00(player, 0x12);
        data_ov020_0228204c.unka58++;
        return 0;
    case 2:
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224dcf4(player, 1, func_ov020_0223c424);
        } else {
            func_ov020_0222c5a4(func_ov020_0223c424);
        }
        data_ov020_0228204c.unka58++;
        return 0;
    case 3:
        if (func_ov020_0222c4dc() == 0) {
            data_ov020_0228204c.unka58 = 1;
            return 0;
        }
        data_ov020_02282a4c.unk6c = (u8)data_ov020_0228204c.selectedPlayer |
                ((u8)(data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex) << 8);
        data_ov020_0228204c.unka58++;
        return 0;
    case 4:
        if (count != 0) {
            Ov020_TributeOwnSlot((u8)data_ov020_02282a4c.unk6c, (u8)(data_ov020_02282a4c.unk6c >> 8));
        }
        if (data_ov020_02282a4c.unk6E > 1) {
            data_ov020_02282a4c.unk6E--;
            data_ov020_0228204c.unka58 = 2;
            return 0;
        }
        data_ov020_0228204c.unka58++;
        return 0;
    }
    return 1;
}
