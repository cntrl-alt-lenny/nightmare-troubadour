#include "game/ov020_chain_state.h"
#include "game/ov020_request_values.h"

extern void Ov020_RequestTributeChoice(int player, u16 excludedLocation, int options);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);
extern int Ov020_TributeOwnSlot(int player, int slot);

int Ov020_StartMystikWok(Ov020Effect *effect) {
    int stats[6];
    int player;
    int slot;

    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_RequestTributeChoice(effect->player, 0xffff, 0);
        gOv020_Chain.startState++;
        return 0;
    case 1:
        player = (u8)data_ov020_02282a4c.replyValues[0];
        slot = (u8)(data_ov020_02282a4c.replyValues[0] >> 8);
        Ov020_ComputeCardStats(player, slot, stats);
        effect->targets[0] = stats[4];
        effect->targets[1] = stats[5];
        Ov020_TributeOwnSlot(player, slot);
        return 1;
    }
    return 0;
}
