#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_ClearDuelBytes(void *dst, int size);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int func_ov020_022338f4(void) {
    int side = data_ov020_0227fc6c.turnPlayer;

    switch (data_ov020_0227fc6c.stepState) {
    case 0:
        Ov020_QueueCommand((side != 0 ? 0x8000 : 0) | 2, 0, 0, 0);
        if (gOv020_PlayerTypes[side] == 1) {
            Ov020_ClearDuelBytes(&data_ov020_0227d478, sizeof(data_ov020_0227d478));
        }
        data_ov020_0227fc6c.stepState++;
        return 0;
    case 1:
        if (Ov020_SlotHasEffect(side, 0xb, 0x1356) != 0) {
            Ov020_QueueSetPlayerFlag(side, 0x17, 1);
            return 1;
        }
        break;
    }
    return 1;
}
