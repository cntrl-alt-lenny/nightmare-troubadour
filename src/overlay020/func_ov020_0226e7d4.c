#include "game/ov020_status.h"
#include "game/main_shared.h"
#include "game/shared_scene.h"

extern int Vram_ResetBgBanks(void);
extern int Vram_ResetObjBanks(void);
extern void GX_SetBankForOBJ(int banks);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_ov020_0226e73c(Ov020DuelStatus *unused);
extern void func_ov020_0226e5d8(Ov020DuelStatus *status, int player, int face);
extern void func_ov020_0226e4ac(Ov020DuelStatus *status, int player);
extern void func_ov020_0226e3c0(Ov020DuelStatus *status, int index);
extern void func_ov020_0226e2c0(void *unused, int kind, int number);

#define REG_DISPCNT (*(volatile u32 *)0x04000000)

void func_ov020_0226e7d4(Ov020DuelStatus *status, int visible) {
    u32 planes;

    status->visible = visible;
    status->unk5c = data_02094c60.unk42 == 0;
    if (status->enabled == 0) {
        return;
    }
    if (visible) {
        planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~0x1e) << 8);
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        GX_SetBankForOBJ(0x60);
        REG_DISPCNT = (REG_DISPCNT & 0xffcfffef) | 0x10;
        Layer_SetSpriteMapping(4, 0);
        func_ov020_0226e73c(status);
        func_ov020_0226e5d8(status, 0, status->faces[0]);
        func_ov020_0226e5d8(status, 1, status->faces[1]);
        func_ov020_0226e4ac(status, status->turnPlayer);
        func_ov020_0226e3c0(status, status->phase);
        if (status->resultBanner) {
            func_ov020_0226e2c0(status, gSharedState.duelResult, 1);
        }
        planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 0x10) << 8);
    } else {
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~0x1e) << 8);
    }
}
