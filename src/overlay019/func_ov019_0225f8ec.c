typedef unsigned int u32;

typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    int unk0;
    u32 unk4_0 : 1;
    u32 unk4_1 : 2;
    u32 unk4_3 : 1;
    int unk8;
} Unk021b8cec;

typedef struct {
    int unk0;
    int unk4;
} Ov000Obj;

typedef struct {
    int unk0;
    char pad4[8];
    Unk021b8cec *unkC;
    char pad10[4];
    Unk021b8cec *unk14;
    char pad18[4];
    Ov000Obj unk1C;
} Unk_0225f8ec;

typedef struct {
    char pad0[0xfc];
    unsigned unkFC;
} State;

extern const Vec data_ov019_0225fdfc;
extern const Vec data_ov019_0225fe14;
extern State gG3dGlobal;
extern int gG3dGlobal_ModelRotation[];

extern void func_ov000_021b8c98(Unk021b8cec *obj, unsigned int value);
extern void func_ov000_021b8c80(Unk021b8cec *obj, u32 value);
extern void func_ov000_021b8cec(Unk021b8cec *obj);
extern void MTX_Identity33_(int *);
extern void MI_Copy36B(int *, int *);
extern void func_02037754(Vec *);
extern void func_0203777c(Vec *);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(Ov000Obj *obj);

void func_ov019_0225f8ec(Unk_0225f8ec *arg0, int unused2, int unused3, int unused4)
{
    if (arg0->unk0 == 0) {
        return;
    }
    func_ov000_021b8c98(arg0->unkC, 1);
    func_ov000_021b8c80(arg0->unkC, 1);
    func_ov000_021b8cec(arg0->unkC);
    func_ov000_021b8c98(arg0->unk14, 1);
    func_ov000_021b8c80(arg0->unk14, 1);
    func_ov000_021b8cec(arg0->unk14);
    {
        Vec scale = data_ov019_0225fdfc;
        Vec pos = data_ov019_0225fe14;
        int rotation[9];

        MTX_Identity33_(rotation);
        MI_Copy36B(rotation, gG3dGlobal_ModelRotation);
        gG3dGlobal.unkFC &= ~0xa4;
        func_02037754(&scale);
        func_0203777c(&pos);
        NNS_G3dGlbFlushP();
        func_0203a024(&arg0->unk1C);
    }
}
