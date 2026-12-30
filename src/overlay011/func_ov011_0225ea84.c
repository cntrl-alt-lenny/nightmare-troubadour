typedef unsigned char u8;
typedef unsigned int u32;

typedef struct G3dTex G3dTex;

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

typedef struct {
    G3dTex *unk0;
    void *unk4;
    void *unk8;
} Ov000Texture;

typedef struct {
    char pad0[0x54];
    void *unk54;
    int unk58;
    char pad5c[0x58];
    u32 unkb4_0 : 1;
    u32 unkb4_1 : 1;
    char padb8[0x24];
} Obj;

typedef struct {
    Obj unk0[4];
    char pad370[4];
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} ObjGroup;

typedef struct {
    char pad0[8];
    Obj unk8;
    Obj unke4;
    char pad1c0[0x7f4];
    Ov000Texture *unk9b4;
    ObjGroup unk9b8;
    int unkd3c;
    int unkd40;
    u8 unkd44;
} Ov011_0226c2e4;

extern Ov011_0226c2e4 data_ov011_0226c2e4;
extern Obj data_ov011_0226c3c8;
extern const char data_ov011_0226bd54[];
extern const char data_ov011_0226bd6c[];

extern void func_ov011_0225f5cc(void);
extern void *func_02006d98(const char *path, int mode);
extern Ov000Texture *func_ov000_021b9650(int unk0, void *file);
extern int func_ov000_021b91b4(Ov000Texture *texture);
extern void func_ov000_021ba204(Obj *obj, Ov000Texture *texture);
extern void func_ov000_021ba2fc(Obj *obj, int a, int b, int c, int d);
extern void func_ov000_021ba2f0(Obj *obj, int x, int y);
extern void func_ov000_021ba354(Obj *obj, int x, int y);
extern void func_ov000_021ba344(Obj *obj, int z);
extern void func_ov000_021bb318(Obj *obj, Ov000Texture *texture);
extern int func_ov011_0225f2c4(Obj *obj, int, int, int);
/* Defined with (void); it passes r0 and r1 on to its callee. */
extern void func_ov000_021bb5d8(Obj *obj, int value);
extern void func_ov000_021bb6cc(Obj *obj, u32 value);
extern void func_ov000_021bb310(Obj *obj, u32 value);
extern void func_ov011_022663d8(void);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha, int miscFlags);
extern void func_ov000_021bdbcc(void);
extern void func_ov011_02264164(void);
extern void func_ov011_02265cf8(void);
extern void func_ov011_02268d74(void);
extern int func_ov011_0226b830(void);
extern int func_ov011_0225f150(int *args);
extern void Main_SetTransferPoll(int (*poll)(int *args));
extern void func_ov011_02265530(void);
extern void func_ov011_022630c8(void);
extern int func_ov011_022658f0(void);
extern int func_ov011_0226554c(void);
extern void func_ov011_022617d0(void);
extern void func_ov011_0225ea6c(int value);
extern void func_ov011_0225fba4(ObjGroup *group);
extern void func_ov000_021ba600(void);
extern void GX_DispOn(void);

int func_ov011_0225ea84(void) {
    Ov011_0226c2e4 *work = &data_ov011_0226c2e4;
    Obj *obj;
    void *file;
    Ov000Texture *texture;

    func_ov011_0225f5cc();
    obj = &data_ov011_0226c3c8;
    switch (data_ov011_0226c2e4.unkd40) {
    case 0:
    case 3:
        file = func_02006d98(data_ov011_0226bd54, 4);
        break;
    case 1:
    case 2:
        file = func_02006d98(data_ov011_0226bd6c, 4);
        break;
    }
    texture = func_ov000_021b9650(0, file);
    func_ov000_021b91b4(texture);
    func_ov000_021ba204(obj, texture);
    work->unk9b4 = texture;
    func_ov000_021ba2fc(obj, 0, 0x10000, 0x100000, 0x90000);
    func_ov000_021ba2f0(obj, 0x100000, 0x90000);
    func_ov000_021ba354(obj, 0, 0x10000);
    func_ov000_021ba344(obj, 0x70);

    obj = &work->unk8;
    func_ov000_021bb318(obj, 0);
    func_ov011_0225f2c4(obj, 0, 0x15, 0);
    func_ov000_021bb5d8(obj, 9);
    func_ov000_021bb6cc(obj, 1);
    func_ov000_021bb310(obj, 0x20);

    func_ov011_022663d8();
    NNS_G3dGlbLightVector(0, 0, 0, -0x1000);
    NNS_G3dGlbLightVector(1, -0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(2, 0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(3, 0, -0x1000, 0);
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightColor(1, 0x7fff);
    NNS_G3dGlbLightColor(2, 0x7fff);
    NNS_G3dGlbLightColor(3, 0x7fff);
    G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 0x1f, 0x800);
    func_ov000_021bdbcc();
    func_ov011_02264164();
    func_ov011_02265cf8();
    func_ov011_02268d74();
    func_ov011_0226b830();
    Main_SetTransferPoll(func_ov011_0225f150);
    func_ov011_02265530();
    func_ov011_022630c8();
    func_ov011_022658f0();
    func_ov011_0226554c();
    func_ov011_022617d0();
    func_ov011_0225ea6c(0);
    func_ov011_0225fba4(&work->unk9b8);
    func_ov000_021ba600();
    GX_DispOn();
    REG_DB_DISPCNT |= 0x10000;
    return 1;
}
