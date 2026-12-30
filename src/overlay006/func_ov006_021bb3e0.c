#include "game/ov006_shared.h"

extern Ov006_021bb7dc data_ov006_021c0370;
extern Ov006_021c03f4 data_ov006_021c03f4;

extern int func_ov006_021be41c(Ov006_021bb7dc *state);
extern int func_ov006_021bee04(Ov006_021c03f4 *state);
extern int ScriptPlayer_Update(void);
extern int func_ov006_021be414(void *self);
extern int func_ov006_021bedfc(void *self);
extern int ScriptPlayer_Draw(void);

int func_ov006_021bb3e0(void) {
    int running = func_ov006_021be41c((Ov006_021bb7dc *)&data_ov006_021c0370);

    func_ov006_021bee04((Ov006_021c03f4 *)&data_ov006_021c03f4);
    ScriptPlayer_Update();
    func_ov006_021be414(&data_ov006_021c0370);
    func_ov006_021bedfc(&data_ov006_021c03f4);
    ScriptPlayer_Draw();
    return running == 0;
}
