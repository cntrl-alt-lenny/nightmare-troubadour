#include "../game/scene2d.h"
#include "../game/ov020_status.h"
#include "../game/main_shared.h"
#include "../game/shared_scene.h"

extern int Vram_ResetBgBanks(void);
extern int Vram_ResetObjBanks(void);
extern void GX_SetBankForOBJ(int banks);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_ov020_0226c134(Ov020DuelStatus *unused);
extern void func_ov020_0226bfd4(Ov020DuelStatus *status, int player, int face);
extern void func_ov020_0226bea8(Ov020DuelStatus *status, int player);
extern void func_ov020_0226bdbc(Ov020DuelStatus *status, int index);
extern void func_ov020_0226bcbc(void *unused, int kind, int number);

void func_ov020_0226c1cc(Ov020DuelStatus *status, int visible) {
    u32 planes;

    status->visible = visible;
    status->unk5c = data_02093340.unk42 == 0;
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
        func_ov020_0226c134(status);
        func_ov020_0226bfd4(status, 0, status->faces[0]);
        func_ov020_0226bfd4(status, 1, status->faces[1]);
        func_ov020_0226bea8(status, status->turnPlayer);
        func_ov020_0226bdbc(status, status->phase);
        if (status->resultBanner) {
            func_ov020_0226bcbc(status, gSharedState.duelResult, 1);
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
