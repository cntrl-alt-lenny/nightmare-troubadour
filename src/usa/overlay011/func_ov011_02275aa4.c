#include "../game/ov000_object.h"
#include "../game/ov011_work.h"
#include "../game/ov000_shared.h"
#include "../game/scene2d.h"

extern Ov000Object data_ov011_02283208;
extern const char data_ov011_02282b94[];
extern const char data_ov011_02282bac[];

extern void func_ov011_022765ec(void);
extern void *func_02006cbc(const char *path, int mode);
extern int func_ov000_021b7108(Ov000Texture *texture);
extern void func_ov000_021b8250(Ov000Object *obj, int a, int b, int c, int d);
extern void func_ov000_021b8244(Ov000Object *obj, int x, int y);
extern void func_ov000_021b82a8(Ov000Object *obj, int x, int y);
extern void func_ov000_021b8298(Ov000Object *obj, int z);
extern void func_ov000_021b926c(Ov000Object *obj, Ov000Texture *texture);
extern int func_ov011_022762e4(Ov000Object *obj, int, int, int);
extern void func_ov000_021b9620(Ov000Object *obj, u32 value);
extern void func_ov000_021b9264(Ov000Object *obj, u32 value);
extern void func_ov011_0227d3c8(void);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha, int miscFlags);
extern void func_ov000_021bbb20(void);
extern void func_ov011_0227b184(void);
extern void func_ov011_0227cce8(void);
extern void func_ov011_0227fbc8(void);
extern int func_ov011_02282684(void);
extern int func_ov011_02276170(void);
extern void Main_SetTransferPoll(int (*poll)(void));
extern void func_ov011_0227c550(void);
extern void func_ov011_0227a0e8(void);
extern int func_ov011_0227c910(void);
extern int func_ov011_0227c56c(void);
extern void func_ov011_022787f0(void);
extern void func_ov011_02275a8c(int value);
extern void func_ov000_021b8554(void);
extern void GX_DispOn(void);

int func_ov011_02275aa4(void) {
    Ov011Work *work = &data_ov011_02283124;
    Ov000Object *obj;
    void *file;
    Ov000Texture *texture;

    func_ov011_022765ec();
    obj = &data_ov011_02283208;
    switch (data_ov011_02283124.unkd40) {
    case 0:
    case 3:
        file = func_02006cbc(data_ov011_02282b94, 4);
        break;
    case 1:
    case 2:
        file = func_02006cbc(data_ov011_02282bac, 4);
        break;
    }
    texture = func_ov000_021b75a4(0, file);
    func_ov000_021b7108(texture);
    func_ov000_021b8158(obj, texture);
    work->unk9b4 = texture;
    func_ov000_021b8250(obj, 0, 0x10000, 0x100000, 0x90000);
    func_ov000_021b8244(obj, 0x100000, 0x90000);
    func_ov000_021b82a8(obj, 0, 0x10000);
    func_ov000_021b8298(obj, 0x70);

    obj = &work->unk8;
    func_ov000_021b926c(obj, 0);
    func_ov011_022762e4(obj, 0, 0x15, 0);
    func_ov000_021b952c(obj, 9);
    func_ov000_021b9620(obj, 1);
    func_ov000_021b9264(obj, 0x20);

    func_ov011_0227d3c8();
    NNS_G3dGlbLightVector(0, 0, 0, -0x1000);
    NNS_G3dGlbLightVector(1, -0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(2, 0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(3, 0, -0x1000, 0);
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightColor(1, 0x7fff);
    NNS_G3dGlbLightColor(2, 0x7fff);
    NNS_G3dGlbLightColor(3, 0x7fff);
    G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 0x1f, 0x800);
    func_ov000_021bbb20();
    func_ov011_0227b184();
    func_ov011_0227cce8();
    func_ov011_0227fbc8();
    func_ov011_02282684();
    Main_SetTransferPoll(func_ov011_02276170);
    func_ov011_0227c550();
    func_ov011_0227a0e8();
    func_ov011_0227c910();
    func_ov011_0227c56c();
    func_ov011_022787f0();
    func_ov011_02275a8c(0);
    func_ov011_02276bc4(&work->unk9b8);
    func_ov000_021b8554();
    GX_DispOn();
    REG_DB_DISPCNT |= 0x10000;
    return 1;
}
