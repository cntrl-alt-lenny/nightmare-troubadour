#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"

extern void DC_StoreAll(void);
extern void func_02037ed8(G3dRenderObj *obj);

void func_ov000_021b6c14(G3dRenderObj *record) {
    if (record->model == 0) {
        return;
    }
    DC_StoreAll();
    func_02037ed8(record);
}
