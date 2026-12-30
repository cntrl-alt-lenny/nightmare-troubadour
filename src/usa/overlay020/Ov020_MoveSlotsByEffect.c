#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern u32 func_ov020_021d715c(Ov020Effect *effect, u32 mask, int flag);
extern void func_ov020_021d69dc(int player, int slot, int flag, int id, int opposing);
extern int func_ov020_021ec388(void);
extern int Ov020_CountActiveCards(int id);
extern void Ov020_BeginEventGroup(void);
extern int Card_IsFusion(int id);
extern int func_ov020_021d5ca4(int player, int slot, int kind, int flags, int id);
extern void Ov020_EndEventGroup(void);

u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags) {
    int i;
    u32 selected;
    int player;
    int slot;
    int bit;
    int position;
    int side;
    int index;
    u32 saved;
    int flag;

    flag = (flags & 2) != 0;
    saved = gOv020_Duel.leavingSlots;
    selected = func_ov020_021d715c(effect, mask, flag);
    for (i = 0; i < 2; i++) {
        player = data_ov020_0227fc6c.turnPlayer ^ i;
        for (slot = 0, bit = player << 4; slot <= 10; bit++, slot++) {
            if (selected & (1 << bit)) {
                func_ov020_021d69dc(player, slot, flag, effect->id, player != effect->player);
            }
        }
    }
    if (gOv020_Duel.leavingSlots != 0) {
        func_ov020_021ec388();
        if (Ov020_CountActiveCards(0x1332) != 0) {
            flags |= 0x10000;
        }
        Ov020_BeginEventGroup();
        gOv020_Duel.leavingSlots = saved | selected;
        for (i = 0; i < 2; i++) {
            side = data_ov020_0227fc6c.turnPlayer ^ i;
            for (index = 0, position = side << 4; index <= 10; position++, index++) {
                if (selected & (1 << position)) {
                    int code;

                    if (Card_IsFusion(Ov020_GetSlot(side, index)->card.id) != 0 &&
                            (kind == 11 || kind == 13)) {
                        code = 12;
                    } else {
                        code = kind;
                    }
                    gOv020_Duel.leavingSlots &= ~(1 << position);
                    func_ov020_021d5ca4(side, index, code,
                            flags + (side != (effect->player ^ effect->swapPlayer)), effect->id);
                }
            }
        }
        Ov020_EndEventGroup();
    }
    return gOv020_Duel.leavingSlots ^ saved;
}
