#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u32 card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
} Unk_02280674;

typedef struct {
    u16 player : 1;
    u16 unk0_1 : 15;
    u8 pad2[0x16];
} UnkLinkLocation;

extern Unk_02280674 data_ov020_02280674;
extern UnkLinkLocation data_ov020_02280576[];

extern int Card_IsMonster(int id);
extern int Ov020_IsCardNegatedByField(int player, int id);
extern int Ov020_CanUseFaceUpEffect(Ov020Effect *effect, Ov020Effect *other);
extern int Ov020_CanPlayHandOrSetCard(Ov020Effect *effect, Ov020Effect *other);
extern int func_ov020_021ee094(Ov020Effect *self);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern int func_ov020_021c5f0c(int player, u32 cardId);
extern int func_ov020_02244768(int player);

int func_ov020_0224a474(int player, const CardFunctionEntry *entry, Ov020Effect *previous) {
    int slot;
    int id = entry->card;
    int i;
    int index;

    for (i = 0; i < data_ov020_02280674.unk80; i++) {
        if (player == data_ov020_02280576[i].player && id == gOv020_Chain.links[i].id) {
            return 0;
        }
    }
    if (!Card_IsMonster(id) && Ov020_IsCardNegatedByField(player, id)) {
        return 0;
    }
    for (slot = 0; slot <= 10; slot++) {
        if (id == Ov020_GetSlot(player, slot)->card.id) {
            Ov020Effect card = {0};
            int valid;

            card.id = (u16)id;
            card.player = (u16)player;
            card.slot = (u16)slot;
            card.copy = (u16)(Ov020_GetSlot(player, slot)->card.player +
                Ov020_GetSlot(player, slot)->card.index * 2);
            if (Ov020_GetSlot(player, slot)->faceUp != 0) {
                valid = Ov020_CanUseFaceUpEffect(&card, previous);
            } else {
                valid = Ov020_CanPlayHandOrSetCard(&card, previous);
            }
            if (valid && !func_ov020_021ee094(&card) && entry->function(&card, previous)) {
                data_ov020_0228204c.selectionPlayer = player;
                func_ov020_0222c098(player, slot, 0, 3);
                return 1;
            }
        }
    }
    index = func_ov020_021c5f0c(player, entry->card);
    if (index >= 0 && func_ov020_02244768(player)) {
        Ov020Effect card = {0};

        card.id = id;
        card.player = (u16)player;
        card.slot = 11;
        card.copy = (u16)(gOv020_Duel.players[player & 1].hand[index].player +
            gOv020_Duel.players[player & 1].hand[index].index * 2);
        if (Ov020_CanPlayHandOrSetCard(&card, previous) && entry->function(&card, previous)) {
            data_ov020_0228204c.selectionPlayer = player;
            func_ov020_0222c098(player, 11, index, 3);
            return 1;
        }
    }
    return 0;
}
