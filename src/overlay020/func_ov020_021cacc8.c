#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_shared.h"

typedef struct {
    u8 pad0[0xf98];
    u32 unkF98;
} Unk_0228104c;

extern Ov020DuelView data_ov020_0228204c;
extern Unk_0228104c data_ov020_0228104c;

extern void func_ov020_021bd620(int player, int slot, u16 effect, int all);
extern void func_ov020_021bd300(void);

void func_ov020_021cacc8(void) {
    u16 removeEffect = gOv020_CommandQueue.current.a;

    if (data_ov020_0228204c.linked == 0
        || data_ov020_0228204c.turnPlayer == gOv020_DuelInfo.localPlayer) {
        if (removeEffect != 0) {
            func_ov020_021bd620(data_ov020_0228204c.turnPlayer, 11, 0x11ed, 1);
        }
        data_ov020_0228204c.unk9EC = 12;
        data_ov020_0228204c.unk9F0 = 0;
    }
    data_ov020_0228104c.unkF98 &= ~2;
    data_ov020_0228104c.unkF98 &= ~1;
    func_ov020_021bd300();
    gOv020_CommandQueue.active = 0;
}
