#include "../game/ov020_command.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_shared.h"

extern int func_ov020_02255098(int kind, int a, int b, int c);

void Ov020_CommandShowFusionMaterial(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;

    func_ov020_02255098(0x2b, player, gOv020_CommandQueue.current.a, gOv020_CommandQueue.current.b);
    data_ov020_022803cc.replyValues[0] = 0;
    data_ov020_022803cc.replyValues[1] = 0;
    data_ov020_022803cc.replyValues[2] = 0;
    data_ov020_022803cc.replyValues[3] = 0;
    gOv020_CommandQueue.active = 0;
}
