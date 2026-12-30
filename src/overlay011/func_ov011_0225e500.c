typedef unsigned char u8;
typedef unsigned int u32;

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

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
    char pad0[0xe4];
    Obj unke4;
    char pad1c0[0x7f8];
    ObjGroup unk9b8;
    int unkd3c;
    int unkd40;
    u8 unkd44;
} Ov011_0226c2e4;

typedef struct {
    u8 pad0[0xbfe];
    u8 unkbfe;
    u8 padbff;
    u32 unkc00_0 : 16;
    u32 unkc00_16 : 1;
} Ov011_0227da00;

extern Ov011_0226c2e4 data_ov011_0226c2e4;
extern Ov011_0227da00 data_ov011_0227da00;

extern char *func_ov011_022662d0(void);
extern void Ov000_FadeOut(int white, int frames);
extern int Ov000_IsFadeOver(void);
extern void func_ov011_0225e6a4(void);
extern void func_ov011_022617d0(void);
extern void func_ov011_022662f4(void);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G3d_ResetDrawingState(void);
extern void func_ov000_021b81f4(void);
extern int func_ov000_021ba1c8(Obj *obj);
extern void func_ov000_021ba118(Obj *obj);
extern void func_ov011_0225ea68(void);
extern u32 func_ov011_0226ac84(void);
extern void func_ov011_0225fdb0(void);
extern void func_ov011_02261db4(void);
extern void func_ov011_022666dc(void);
extern void func_ov011_02264f34(void);
extern int func_ov011_0226add4(void);
extern int func_ov011_0225fc48(void);
extern void func_ov011_02264e30(void);
extern int func_ov011_0226659c(void);
extern int func_ov011_0226ad44(void);
extern void func_ov011_0225f6d0(ObjGroup *group);
extern void func_ov011_0225f8e0(Obj *objs);
extern void func_ov000_021bb740(void);
extern void SpriteList_Send(int);
extern void SpriteList_Clear(int);
extern void Ov000_UpdateScreens(void);

int func_ov011_0225e500(void) {
    Ov011_0226c2e4 *work = &data_ov011_0226c2e4;
    Obj *obj;

    if (func_ov011_022662d0() != 0 && work->unkd44 != 4) {
        work->unkd44 = 4;
        Ov000_FadeOut(0, 0x10);
    }
    switch (work->unkd44) {
    case 0:
        if (Ov000_IsFadeOver()) {
            work->unkd44++;
        }
        break;
    case 4:
        if (Ov000_IsFadeOver()) {
            return 1;
        }
        break;
    case 1:
        func_ov011_0225e6a4();
        break;
    case 2:
        func_ov011_0225e6a4();
        break;
    case 3:
        work->unkd44 = 1;
        break;
    }
    func_ov011_022617d0();
    func_ov011_022662f4();
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    G3d_ResetDrawingState();
    func_ov000_021b81f4();
    obj = &work->unke4;
    func_ov000_021ba1c8(obj);
    func_ov000_021ba118(obj);
    func_ov011_0225ea68();
    if (func_ov011_0226ac84() == 0 && !data_ov011_0227da00.unkc00_16) {
        func_ov011_0225fdb0();
    } else {
        func_ov011_02261db4();
    }
    func_ov011_022666dc();
    func_ov011_02264f34();
    func_ov011_0226add4();
    func_ov011_0225fc48();
    func_ov011_02264e30();
    func_ov011_0226659c();
    func_ov011_0226ad44();
    func_ov011_0225f6d0(&work->unk9b8);
    func_ov011_0225f8e0(work->unk9b8.unk0);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    func_ov000_021bb740();
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    Ov000_UpdateScreens();
    return 0;
}
