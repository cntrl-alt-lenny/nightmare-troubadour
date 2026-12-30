#include "game/ov020_player.h"
#include "game/ov020_command.h"

extern int Ov020_IsScreenCommandBusy(int kind);
extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_GetBattlePositionAt(int player, int loc, int idx);
extern int Ov020_IsCardVisible(int player, int loc, int idx);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021bc3bc(int player, int slot, int effectId);
extern void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value);

void Ov020_CommandMoveCopyAndSetSummonFlags(void) {
    int copy = gOv020_CommandQueue.current.b;
    int player = gOv020_CommandQueue.current.a & 0xff;
    int slot = (gOv020_CommandQueue.current.a >> 8) & 0xff;
    int cardId = Ov020_GetCopyCardId(copy);
    int faceUp = gOv020_CommandQueue.current.c & 0xff;
    int battlePosition = (gOv020_CommandQueue.current.c >> 8) & 0xff;
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0: {
        u32 location;
        int playerAndArea;
        int sourceArea;
        int sourceIndex;
        Ov020CardWord *word;

        if (Ov020_IsScreenCommandBusy(-1) != 0) {
            return;
        }
        location = Ov020_FindCard(copy);
        playerAndArea = (u16)location;
        sourceIndex = (location >> 16) & 0xffff;
        sourceArea = (playerAndArea >> 8) & 0xff;
        word = Ov020_GetCardWord((u8)location, (u8)sourceArea, (u16)sourceIndex);
        word->destroyed = 0;
        word->battleDestructionMark = 0;
        word->fromEarlierTurn = 0;
        word->used = 0;
        Ov020_CopyCardWord(&gOv020_MovingCard, word);
        from.player = (u8)location;
        from.area = (u8)sourceArea;
        from.index = (u16)sourceIndex;
        from.battlePosition = (u16)Ov020_GetBattlePositionAt(from.player, from.area, from.index);
        from.faceUp = (u16)Ov020_IsCardVisible(from.player, from.area, from.index);
        to.player = (u16)player;
        to.area = (u16)slot;
        to.index = 0;
        to.battlePosition = (u16)battlePosition;
        to.faceUp = (u16)faceUp;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021c4d74(to.player, to.area, (u16)((u8)faceUp | ((u8)battlePosition << 8)),
                            &gOv020_MovingCard);
        func_ov020_021ca198(player, slot, 1, 1);
        Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    }
    case 1:
        if (Ov020_SlotHasEffect(player, 0xb, 0x15c7)) {
            func_ov020_021bd774(player, slot, 1, 0x15c7, func_ov020_021bc3bc(player, 0xb, 0x15c7));
        }
        Ov020_StartScreenCommand(0x34, (u16)((u8)player | ((u8)slot << 8)),
                                 (u16)((u8)faceUp | ((u8)battlePosition << 8)), cardId);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x34) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
