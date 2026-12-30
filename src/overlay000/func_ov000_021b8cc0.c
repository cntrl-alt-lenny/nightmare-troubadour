#include "game/ov000_object.h"
#include "game/ov000_shared.h"

extern void DC_StoreAll(void);
extern void func_0203a024(G3dRenderObj *obj);

void func_ov000_021b8cc0(G3dRenderObj *record) {
    if (record->model == 0) {
        return;
    }
    DC_StoreAll();
    func_0203a024(record);
}
