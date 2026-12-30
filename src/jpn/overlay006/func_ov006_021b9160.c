#include "../game/ov006_shared.h"

extern int func_ov006_021bc0e8(Ov006_021bb7dc *state);
extern int func_ov006_021bcad4(Ov006_021c03f4 *state);
extern int ScriptPlayer_Update(void);
extern int func_ov006_021bc0e0(void *self);
extern int func_ov006_021bcacc(void *self);
extern int ScriptPlayer_Draw(void);

int func_ov006_021b9160(void) {
    int running = func_ov006_021bc0e8((Ov006_021bb7dc *)&data_ov006_021be1f0);

    func_ov006_021bcad4((Ov006_021c03f4 *)&data_ov006_021be274);
    ScriptPlayer_Update();
    func_ov006_021bc0e0(&data_ov006_021be1f0);
    func_ov006_021bcacc(&data_ov006_021be274);
    ScriptPlayer_Draw();
    return running == 0;
}
