#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_shared.h"

typedef struct {
    u8 pad0[0xf98];
    u32 unkF98;
} Unk_0228104c;

extern Ov020DuelView data_ov020_0228204c;
extern Unk_0228104c data_ov020_0228104c;

extern void func_ov020_021c0aac(int player, int slot);

void func_ov020_021cab50(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;

    if (data_ov020_0228204c.linked == 0
        || data_ov020_0228204c.turnPlayer == gOv020_DuelInfo.localPlayer) {
        data_ov020_0228204c.unk9EC = 11;
        data_ov020_0228204c.unk9F0 = 0;
    }
    func_ov020_021c0aac(player, slot);
    data_ov020_0228104c.unkF98 &= ~2;
    gOv020_CommandQueue.active = 0;
}
