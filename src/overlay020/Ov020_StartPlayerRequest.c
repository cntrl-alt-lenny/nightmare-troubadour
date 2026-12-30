#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x5c];
    u16 unk5c[2];
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern void Ov020_ActivatePlayerRequest(void);

void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second) {
    data_ov020_0228204c.requestPlayer = player;
    data_ov020_0228204c.requestKind = kind;
    data_ov020_02282a4c.unk5c[0] = first;
    data_ov020_02282a4c.unk5c[1] = second;
    Ov020_ActivatePlayerRequest();
}
