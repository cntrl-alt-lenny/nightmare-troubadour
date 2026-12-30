#include "../game/ov020_chain_state.h"
#include "../game/ov020_turn_view.h"

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

extern int func_ov020_022298a0(Ov020Effect *effect, Ov020SlotTest test);
extern void func_ov020_02229f38(int player, int slot, int index, int action);
extern int func_ov020_0224de30(int player, u32 mask, int arg2);
extern int func_ov020_0224e144(int player, u32 mask);
extern int func_ov020_0224e244(int player, u32 mask, int unk2);
extern int func_ov020_0224e680(int player, u32 mask, int unk2, int unk3);
extern int Ov020_AiPickRandomSlot(int player, unsigned int mask);

void func_ov020_0224c068(int player, int id, Ov020SlotTest test) {
    u32 mask = func_ov020_022298a0(gOv020_Chain.effect, test);
    int slot;

    data_ov020_0227fc6c.selectionPlayer = player;
    switch (id) {
    case 1:
        slot = func_ov020_0224e244(1 - player, mask, 0);
        if (slot >= 0) {
            func_ov020_02229f38(1 - player, slot, 0, 0xb);
            return;
        }
        slot = func_ov020_0224de30(player, mask, 0);
        if (slot >= 0) {
            func_ov020_02229f38(player, slot, 0, 0xb);
            return;
        }
        break;
    case 0x1147:
    case 0x1254:
    case 0x12e3:
    case 0x1470:
    case 0x1711:
    case 0x1738:
    case 0x17f2:
        slot = func_ov020_0224e244(1 - player, mask, 1);
        if (slot >= 0) {
            func_ov020_02229f38(1 - player, slot, 0, 0xb);
            return;
        }
        slot = func_ov020_0224e144(player, mask);
        if (slot >= 0) {
            func_ov020_02229f38(player, slot, 0, 0xb);
            return;
        }
        break;
    case 0x1391:
    case 0x151e:
        slot = func_ov020_0224e680(player, mask, 1, 0);
        if (slot >= 0) {
            func_ov020_02229f38(player, slot, 0, 0xb);
            return;
        }
        break;
    case 0x140a:
    case 0x1476:
    case 0x148a:
        slot = func_ov020_0224e680(1 - player, mask, -1, -1);
        if (slot >= 0) {
            func_ov020_02229f38(1 - player, slot, 0, 0xb);
            return;
        }
        slot = func_ov020_0224e680(player, mask, 1, 1);
        if (slot >= 0) {
            func_ov020_02229f38(player, slot, 0, 0xb);
            return;
        }
        break;
    }
    slot = Ov020_AiPickRandomSlot(1 - player, mask);
    if (slot >= 0) {
        func_ov020_02229f38(1 - player, slot, 0, 0xb);
        return;
    }
    slot = Ov020_AiPickRandomSlot(player, mask);
    if (slot >= 0) {
        func_ov020_02229f38(player, slot, 0, 0xb);
    }
}
