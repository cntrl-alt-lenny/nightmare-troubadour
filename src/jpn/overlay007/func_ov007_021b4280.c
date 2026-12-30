#include "../game/ov007_shared.h"
#include "../game/ov000_core.h"

typedef unsigned int u32;

extern u32 data_02067004;
extern u32 data_02092534;

extern int ScriptPlayer_Update(void);
extern void func_0200b11c(void);
extern int func_ov007_021b4a98(Ov007_021b8e90 *arg0);
extern int func_ov007_021b5990(Ov007_021b8ecc *arg0);
extern int ScriptPlayer_Draw(void);
extern void func_0200ad08(void);

int func_ov007_021b4280(void) {
    int running = 1;

    if (func_ov007_021b4aa0(&data_ov007_021b6cb0) == 0) {
        running = 0;
    }
    func_ov007_021b5998(&data_ov007_021b6cec);
    ScriptPlayer_Update();
    func_0200b11c();
    func_ov007_021b4a98(&data_ov007_021b6cb0);
    func_ov007_021b5990(&data_ov007_021b6cec);
    ScriptPlayer_Draw();
    func_0200ad08();
    REG_SWAP_BUFFERS = (data_02067004 << 1) | data_02092534;
    return running == 0;
}
