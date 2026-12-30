#include "../game/ov006_shared.h"

extern int func_ov006_021bc2fc(Ov006_021bb7dc *state);
extern int func_ov006_021bcce8(Ov006_021c03f4 *state);
extern int ScriptPlayer_Update(void);
extern int func_ov006_021bc2f4(void *self);
extern int func_ov006_021bcce0(void *self);
extern int ScriptPlayer_Draw(void);

int func_ov006_021b9340(void) {
    int running = func_ov006_021bc2fc((Ov006_021bb7dc *)&data_ov006_021be3f0);

    func_ov006_021bcce8((Ov006_021c03f4 *)&data_ov006_021be474);
    ScriptPlayer_Update();
    func_ov006_021bc2f4(&data_ov006_021be3f0);
    func_ov006_021bcce0(&data_ov006_021be474);
    ScriptPlayer_Draw();
    return running == 0;
}
