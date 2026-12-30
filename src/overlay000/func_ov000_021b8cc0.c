#include "game/ov000_object.h"
#include "game/ov000_shared.h"

typedef struct {
    int unk0;
    int unk4;
} Ov000ObjView;

extern void DC_StoreAll(void);
extern void func_0203a024(Ov000Obj *obj);

void func_ov000_021b8cc0(Ov000Object *record) {
    Ov000ObjView *obj = (Ov000ObjView *)record;
    if (obj->unk4 == 0) {
        return;
    }
    DC_StoreAll();
    func_0203a024((Ov000Obj *)obj);
}
