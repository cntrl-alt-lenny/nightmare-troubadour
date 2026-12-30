#include "../game/ov007_shared.h"
#include "../game/ov000_core.h"

typedef unsigned int u32;

extern u32 data_02067044;
extern u32 data_02092594;

extern int ScriptPlayer_Update(void);
extern void func_0200b150(void);
extern int func_ov007_021b4b98(Ov007_021b8e90 *arg0);
extern int func_ov007_021b5a90(Ov007_021b8ecc *arg0);
extern int ScriptPlayer_Draw(void);
extern void func_0200ad3c(void);

int func_ov007_021b4380(void) {
    int running = 1;

    if (func_ov007_021b4ba0(&data_ov007_021b6db0) == 0) {
        running = 0;
    }
    func_ov007_021b5a98(&data_ov007_021b6dec);
    ScriptPlayer_Update();
    func_0200b150();
    func_ov007_021b4b98(&data_ov007_021b6db0);
    func_ov007_021b5a90(&data_ov007_021b6dec);
    ScriptPlayer_Draw();
    func_0200ad3c();
    REG_SWAP_BUFFERS = (data_02067044 << 1) | data_02092594;
    return running == 0;
}
