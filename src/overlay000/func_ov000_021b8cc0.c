typedef struct {
    int unk0;
    int unk4;
} Ov000Obj;

extern void DC_StoreAll(void);
extern void func_0203a024(Ov000Obj *obj);

void func_ov000_021b8cc0(Ov000Obj *obj) {
    if (obj->unk4 == 0) {
        return;
    }
    DC_StoreAll();
    func_0203a024(obj);
}
