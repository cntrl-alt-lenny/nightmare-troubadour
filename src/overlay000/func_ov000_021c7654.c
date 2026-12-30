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
    Unk021b8cec *unkC[2];
    Unk021b8cec *unk14;
    char pad18[4];
    Ov000Obj unk1C;
} Unk_021c7654;

typedef struct {
    char pad0[0xfc];
    unsigned unkFC;
} State;

typedef struct {
    char pad0[0x48];
    int unk48;
} Struct_ov000_0225dcc4;

extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;
extern const Vec data_ov000_0225a428;
extern State gG3dGlobal;
extern int gG3dGlobal_ModelRotation[];

extern void func_ov000_021b8c98(Unk021b8cec *obj, unsigned int value);
extern void func_ov000_021b8c80(Unk021b8cec *obj, u32 value);
extern void func_ov000_021b8cec(Unk021b8cec *obj);
extern void func_02042168(int *, int, int);
extern void MI_Copy36B(int *, int *);
extern void func_02037754(Vec *);
extern void func_0203777c(Vec *);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(Ov000Obj *obj);

void func_ov000_021c7654(Unk_021c7654 *arg0, int x, int y, int unused) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int index;

    if (arg0->unk0 == 0) {
        return;
    }
    index = state->unk48;
    func_ov000_021b8c98(arg0->unkC[index], 1);
    func_ov000_021b8c80(arg0->unkC[index], 1);
    func_ov000_021b8cec(arg0->unkC[index]);
    func_ov000_021b8c98(arg0->unk14, 1);
    func_ov000_021b8c80(arg0->unk14, 1);
    func_ov000_021b8cec(arg0->unk14);
    {
        Vec scale = data_ov000_0225a428;
        Vec pos = {0, 0, 0};
        int rotation[9];

        pos.x = x << 12;
        pos.y = y << 12;
        func_02042168(rotation, 0xfc2, -0x2c7);
        MI_Copy36B(rotation, gG3dGlobal_ModelRotation);
        gG3dGlobal.unkFC &= ~0xa4;
        func_02037754(&scale);
        func_0203777c(&pos);
        NNS_G3dGlbFlushP();
        func_0203a024(&arg0->unk1C);
    }
}
