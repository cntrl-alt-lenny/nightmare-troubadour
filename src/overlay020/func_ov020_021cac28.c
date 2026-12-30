#include "game/ov020_command.h"

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer unk0[2];
    u32 unkF98;
} UnkDuel;

extern UnkDuel data_ov020_0228104c;

extern void func_ov020_021bd300(void);

void func_ov020_021cac28(void) {
    data_ov020_0228104c.unkF98 &= ~1;
    func_ov020_021bd300();
    gOv020_CommandQueue.active = 0;
}
