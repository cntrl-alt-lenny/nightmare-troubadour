#include "../game/ov020_piles.h"
#include "../game/ov020_chain_state.h"

extern int Ov020_CountInDeck(int player, int cardId);
extern int Ov020_HasSpellZoneForCard(int player, int cardId);
extern int func_ov020_021e560c(Ov020Effect *effect, int player, int slot);
extern int Ov020_FindFreeSpellZone(int player);
extern int Ov020_PlaceDeckCardByName(int player, int cardId, int slot);
extern void Ov020_QueueEquipLink(int player, u16 source, u16 target);
extern int func_ov020_021ec190(void);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveEquipFromDeck(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target = Ov020_GetTargetSlot(effect, 0);

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountInDeck(effect->player, 0x13ea) == 0
                || Ov020_HasSpellZoneForCard(effect->player, 0x13ea) == 0
                || Ov020_IsTargetStillThere(effect, 0, 0) == 0
                || func_ov020_021e560c(effect, (u8)target, (u8)((u16)target >> 8)) == 0) {
            return 0x78;
        }
        return 0x7f;
    case 0x7f: {
        int slot = Ov020_FindFreeSpellZone(effect->player);

        gOv020_Chain.resolveValue = slot;
        Ov020_PlaceDeckCardByName(effect->player, 0x13ea, slot);
        return 0x7e;
    }
    case 0x7e:
        Ov020_QueueEquipLink(effect->player,
                (u16)((u8)effect->player | ((u8)gOv020_Chain.resolveValue << 8)), (u16)target);
        return 0x7d;
    case 0x7d:
        func_ov020_021ec190();
        return 1;
    case 0x78:
        func_ov020_021d9ae8(effect->player, 0x13ea, 0, 0);
        return 1;
    case 1:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
