#include "game/ov020_command.h"
#include "game/ov020_shared.h"

extern Ov020_02282a4c data_ov020_02282a4c;
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_CommandShowFusionMaterial(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;

    Ov020_StartScreenCommand(0x2b, player, gOv020_CommandQueue.current.a, gOv020_CommandQueue.current.b);
    data_ov020_02282a4c.unk6c = 0;
    data_ov020_02282a4c.unk6E = 0;
    data_ov020_02282a4c.unk70 = 0;
    data_ov020_02282a4c.unk72 = 0;
    gOv020_CommandQueue.active = 0;
}
