typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    int unk0;
    int unk4;
} Ov000Obj;

typedef struct {
    char pad0[4];
    u16 unk4;
} Unk_0225f13c_8;

typedef struct {
    int unk0;
    int unk4;
    Unk_0225f13c_8 *unk8;
} Unk_0225f13c_20;

typedef struct {
    int unk0;
    char pad4[0xc];
    Ov000Obj unk10;
    char pad18[8];
    Unk_0225f13c_20 *unk20;
} Unk_0225f13c;

typedef struct {
    char pad0[0xfc];
    unsigned unkFC;
} State;

extern const Vec data_ov022_02267ac4;
extern const Vec data_ov022_02267ad0;
extern State gG3dGlobal;
extern int gG3dGlobal_ModelRotation[];

extern void func_02042168(int *, int, int);
extern void MI_Copy36B(int *, int *);
extern void func_02037754(Vec *);
extern void func_0203777c(Vec *);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(Ov000Obj *obj);

void func_ov022_0225f13c(Unk_0225f13c *arg0, int x, int y, u32 frame)
{
    if (arg0->unk0 == 0) {
        return;
    }
    arg0->unk20->unk0 = (frame << 12) % (arg0->unk20->unk8->unk4 << 12);
    {
        Vec scale = data_ov022_02267ac4;
        Vec pos = data_ov022_02267ad0;
        int rotation[9];

        pos.x = x << 12;
        pos.y = y << 12;
        func_02042168(rotation, 0x1000, 0);
        MI_Copy36B(rotation, gG3dGlobal_ModelRotation);
        gG3dGlobal.unkFC &= ~0xa4;
        func_02037754(&scale);
        func_0203777c(&pos);
        NNS_G3dGlbFlushP();
        func_0203a024(&arg0->unk10);
    }
}
