#include "game/ov020_battle.h"
#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_saved_slots.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int Card_IsToken(int id);
extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int Card_GetFrame(int id);
extern void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);
extern int Ov020_IsCardVisible(int player, int loc, int idx);

void Ov020_CommandDestroyInBattle(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;
    int removed = gOv020_CommandQueue.current.b & 1;
    int opposing = (gOv020_CommandQueue.current.c & 1) ? 1 : 0;
    Ov020Slot *saved = player == gOv020_Battle.player && slot == gOv020_Battle.slot
                              ? gOv020_SavedBattleSlots
                              : &gOv020_SavedTargetSlot;
    int cardId = saved->card.id;
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        Ov020_StartScreenCommand(0x1f, player, slot, cardId);
        gOv020_CommandQueue.step++;
        gOv020_CommandQueue.remaining = 0;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x1f) == 0) {
            gOv020_CommandQueue.step++;
        }
        return;
    case 2:
        saved->card.opposingEffect = opposing;
        saved->card.destroyed = 1;
        saved->card.battleDestructionMark = 1;
        saved->card.fromEarlierTurn = 0;
        if (player == saved->card.player && slot < 5 && removed == 0 &&
            Card_IsToken(saved->card.id) == 0) {
            Ov020_GetSlot(player, 0xb)->flags |= 0x1000000;
        }
        if (Card_IsMonster(cardId) != 0 && (int)Card_GetLevel(cardId) <= 2 &&
            Card_GetFrame(cardId) == 0) {
            func_ov020_021bd774(player, 0xb, 1, 0x17b2, 0);
        }
        Ov020_CopyCardWord(&gOv020_MovingCard, &saved->card);
        if (player == (gOv020_DuelInfo.localPlayer ^ 1) && opposing) {
            Ov020_AddToDuelRecord(6, 1);
            if (removed && Card_IsToken(cardId) == 0) {
                Ov020_AddToDuelRecord(0x10, 1);
            }
        }
        if (player == gOv020_Battle.player && slot == gOv020_Battle.slot) {
            gOv020_Battle.sides[0].destroy = 0;
        } else if (player == gOv020_Battle.other && slot == gOv020_Battle.otherSlot) {
            gOv020_Battle.sides[1].destroy = 0;
        }
        from.player = (u16)player;
        from.area = (u16)slot;
        from.index = 0xff;
        from.battlePosition = (u16)saved->battlePosition;
        from.faceUp = (u16)saved->faceUp;
        to.player = (u16)gOv020_CommandQueue.card.player;
        to.area = (u16)(removed ? 0xf : 0xe);
        to.index = 1;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021c4d74(to.player, to.area, to.index, &gOv020_MovingCard);
        to.battlePosition = (u16)Ov020_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 3:
        Ov020_StartScreenCommand(0x47, player, gOv020_CommandQueue.card.id, 0);
        gOv020_CommandQueue.step++;
        return;
    case 4:
        if (Ov020_IsScreenCommandBusy(0x47) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
