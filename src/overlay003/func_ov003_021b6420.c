#include "game/main_shared.h"
#include "game/ov003_shared.h"

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

extern char data_ov003_021ba710[];
extern Ov003_021bb224 data_ov003_021bb224;
extern u32 data_02067c84;
extern u32 data_02093e54;
extern Main_02094c60 data_02094c60;
extern int func_ov003_021b6e88(Ov003_021b6be8 *self);
extern int func_ov003_021b7c5c(Ov003_021bb224 *self);
extern void func_0200b2dc(void);
extern int func_ov003_021b6e80(void *self);
extern int func_ov003_021b7c10(Ov003_021b7460 *self);
extern void func_0200aec4(void);

int func_ov003_021b6420(void) {
    func_ov003_021b6e88((Ov003_021b6be8 *)data_ov003_021ba710);
    func_ov003_021b7c5c((Ov003_021bb224 *)&data_ov003_021bb224);
    ScriptPlayer_Update();
    func_0200b2dc();
    func_ov003_021b6e80(data_ov003_021ba710);
    func_ov003_021b7c10((Ov003_021b7460 *)&data_ov003_021bb224);
    ScriptPlayer_Draw();
    func_0200aec4();
    REG_SWAP_BUFFERS = (data_02067c84 << 1) | data_02093e54;
    return data_02094c60.unk44 & 8;
}
