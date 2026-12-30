typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    char pad0[0x5c];
    int unk5c, unk60, unk64, unk68, unk6c;
    int unk70[17];
    unsigned unkB4_0 : 1;
    unsigned unkB4_1 : 1;
} Object;

typedef struct {
    char pad0[0xfc];
    unsigned unkFC;
} State;

extern State gG3dGlobal;
extern int gG3dGlobal_ModelRotation[];
extern void func_02037754(Vec *);
extern void func_0203777c(Vec *);
extern void MI_Copy36B(int *, int *);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void func_ov000_021b8cc0(Object *);

void func_ov000_021ba118(Object *obj)
{
    Vec scale, pos;
    if (!obj->unkB4_1)
        return;
    scale.x = obj->unk5c;
    scale.y = obj->unk60;
    scale.z = 0x1000;
    pos.x = obj->unk64 - 0x80000;
    pos.y = -(obj->unk68 - 0x60000);
    pos.z = obj->unk6c;
    func_02037754(&scale);
    func_0203777c(&pos);
    MI_Copy36B(obj->unk70, gG3dGlobal_ModelRotation);
    gG3dGlobal.unkFC &= ~0xa4;
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    func_ov000_021b8cc0(obj);
}
