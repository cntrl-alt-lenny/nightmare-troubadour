#include "../game/ov020_duel.h"
#include "../game/ov020_shared.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_IsZoneUsable(int player, int slot);
extern int func_ov020_021bb9f0(int player, int slot);

int func_ov020_0223eb64(int player, int area, int index) {
    int slot = area + index;
    u16 link;
    int requiredCount = 0;

    if (slot > 4) {
        return 0;
    }
    if (Ov020_CanTribute(data_ov020_0227d460.player, player, slot) == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id != 0x10bc) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(data_ov020_0227d460.player) == 0) {
        if (data_ov020_0227d460.player != player) {
            return 0;
        }
        if (Ov020_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    switch (data_ov020_0227d460.card) {
    case 0xfde:
        requiredCount = 2;
        break;
    case 0xfdf:
        requiredCount = 4;
        break;
    case 0xfe9:
        requiredCount = 6;
        break;
    }
    link = Ov020_GetSlot(player, slot)->chain;
    while (link != 0) {
        Ov020Node *node = &data_ov020_0227fe14[link];
        int type = node->kind;

        link = node->next;
        if (type == 10) {
            int source = node->pair;
            int sourceSlot = ((u16)source >> 8) & 0xff;
            int sourcePlayer = source & 0xff;

            if (Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id == 0xfee &&
                    func_ov020_021bb9f0(sourcePlayer, sourceSlot) >= requiredCount) {
                return 0x800;
            }
        }
    }
    return 0;
}
