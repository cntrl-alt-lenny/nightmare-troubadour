#include "game/ov020_command.h"
#include "game/ov020_request_values.h"
#include "game/ov020_shared.h"

extern u16 data_ov020_02282ab8[];
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);

void Ov020_CommandRecordFusionMaterial(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;
    int index = gOv020_CommandQueue.current.b;

    if (gOv020_CommandQueue.step == 0) {
        int cardId;

        Ov020_StartScreenCommand(0x2d, player, slot, index);
        cardId = Ov020_GetRawCardIdAt(player, slot, index);
        data_ov020_02282a4c.replyValues[0]++;
        data_ov020_02282ab8[data_ov020_02282a4c.replyValues[0]] = cardId;
        gOv020_CommandQueue.step++;
    }
    if (Ov020_IsScreenCommandBusy(0x2d) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
