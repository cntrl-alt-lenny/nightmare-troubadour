#include "../game/ov020_effects.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_command.h"
#include "../game/ov020_card_word.h"

extern Ov020CardWord gOv020_MovingCard;

extern int func_ov020_02255320(int kind, int a, int b, int c);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void Ov020_ClearDuelBytes(void *dst, int size);
extern void func_ov020_021baf80(int oldSource, u16 newSource);

void Ov020_CommandMoveSlot(void) {
    int src = gOv020_CommandQueue.current.a;
    int sourcePlayer = (u8)src;
    int sourceSlot = (u8)(src >> 8);
    int dst = gOv020_CommandQueue.current.b;
    int targetPlayer = (u8)dst;
    int targetSlot = (u8)(dst >> 8);
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (sourceSlot > 10 || targetSlot > 10) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        Ov020_CopyCardWord(&gOv020_MovingCard, Ov020_GetCardWord(sourcePlayer, sourceSlot, 0));
        from.player = (u16)sourcePlayer;
        from.area = (u16)sourceSlot;
        from.index = 0;
        from.battlePosition = (u16)Ov020_GetSlot(sourcePlayer, sourceSlot)->battlePosition;
        from.faceUp = (u16)Ov020_GetSlot(sourcePlayer, sourceSlot)->faceUp;
        to.player = (u16)targetPlayer;
        to.area = (u16)targetSlot;
        to.index = 0;
        to.battlePosition = from.battlePosition;
        to.faceUp = from.faceUp;
        if (targetSlot >= 5) {
            to.battlePosition = 0;
        }
        func_ov020_02255320(0x18, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    default:
        Ov020_CopyDuelBytes(Ov020_GetSlot(targetPlayer, targetSlot),
                Ov020_GetSlot(sourcePlayer, sourceSlot), sizeof(Ov020Slot));
        Ov020_CopyCardWord(&Ov020_GetSlot(targetPlayer, targetSlot)->card, &gOv020_MovingCard);
        Ov020_ClearDuelBytes(Ov020_GetSlot(sourcePlayer, sourceSlot), sizeof(Ov020Slot));
        gOv020_Duel.leavingSlots &= ~(1u << (sourceSlot + (sourcePlayer << 4)));
        Ov020_GetSlot(targetPlayer, targetSlot)->flags &= ~0x100000;
        func_ov020_021baf80((u16)((u8)sourcePlayer | ((u8)sourceSlot << 8)),
                (u16)((u8)targetPlayer | ((u8)targetSlot << 8)));
        if (targetSlot >= 5) {
            Ov020_ClearSlotEffectChain(Ov020_GetSlot(targetPlayer, targetSlot));
            Ov020_GetSlot(targetPlayer, targetSlot)->battlePosition = 0;
        }
        gOv020_CommandQueue.active = 0;
        return;
    }
}
