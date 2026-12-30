#include "../game/ov000_object.h"
#include "../game/ov011_work.h"
#include "../game/ov000_shared.h"
#include "../game/scene2d.h"

extern Ov000Object data_ov011_02281028;
extern const char data_ov011_022809b4[];
extern const char data_ov011_022809cc[];

extern void func_ov011_0227440c(void);
extern void *func_02006c8c(const char *path, int mode);
extern int func_ov000_021b7008(Ov000Texture *texture);
extern void func_ov000_021b8150(Ov000Object *obj, int a, int b, int c, int d);
extern void func_ov000_021b8144(Ov000Object *obj, int x, int y);
extern void func_ov000_021b81a8(Ov000Object *obj, int x, int y);
extern void func_ov000_021b8198(Ov000Object *obj, int z);
extern void func_ov000_021b916c(Ov000Object *obj, Ov000Texture *texture);
extern int func_ov011_02274104(Ov000Object *obj, int, int, int);
extern void func_ov000_021b9520(Ov000Object *obj, u32 value);
extern void func_ov000_021b9164(Ov000Object *obj, u32 value);
extern void func_ov011_0227b1e8(void);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha, int miscFlags);
extern void func_ov000_021bba24(void);
extern void func_ov011_02278fa4(void);
extern void func_ov011_0227ab08(void);
extern void func_ov011_0227d9e8(void);
extern int func_ov011_022804a4(void);
extern int func_ov011_02273f90(void);
extern void Main_SetTransferPoll(int (*poll)(void));
extern void func_ov011_0227a370(void);
extern void func_ov011_02277f08(void);
extern int func_ov011_0227a730(void);
extern int func_ov011_0227a38c(void);
extern void func_ov011_02276610(void);
extern void func_ov011_022738ac(int value);
extern void func_ov000_021b8454(void);
extern void GX_DispOn(void);

int func_ov011_022738c4(void) {
    Ov011Work *work = &data_ov011_02280f44;
    Ov000Object *obj;
    void *file;
    Ov000Texture *texture;

    func_ov011_0227440c();
    obj = &data_ov011_02281028;
    switch (data_ov011_02280f44.unkd40) {
    case 0:
    case 3:
        file = func_02006c8c(data_ov011_022809b4, 4);
        break;
    case 1:
    case 2:
        file = func_02006c8c(data_ov011_022809cc, 4);
        break;
    }
    texture = func_ov000_021b74a4(0, file);
    func_ov000_021b7008(texture);
    func_ov000_021b8058(obj, texture);
    work->unk9b4 = texture;
    func_ov000_021b8150(obj, 0, 0x10000, 0x100000, 0x90000);
    func_ov000_021b8144(obj, 0x100000, 0x90000);
    func_ov000_021b81a8(obj, 0, 0x10000);
    func_ov000_021b8198(obj, 0x70);

    obj = &work->unk8;
    func_ov000_021b916c(obj, 0);
    func_ov011_02274104(obj, 0, 0x15, 0);
    func_ov000_021b942c(obj, 9);
    func_ov000_021b9520(obj, 1);
    func_ov000_021b9164(obj, 0x20);

    func_ov011_0227b1e8();
    NNS_G3dGlbLightVector(0, 0, 0, -0x1000);
    NNS_G3dGlbLightVector(1, -0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(2, 0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(3, 0, -0x1000, 0);
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightColor(1, 0x7fff);
    NNS_G3dGlbLightColor(2, 0x7fff);
    NNS_G3dGlbLightColor(3, 0x7fff);
    G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 0x1f, 0x800);
    func_ov000_021bba24();
    func_ov011_02278fa4();
    func_ov011_0227ab08();
    func_ov011_0227d9e8();
    func_ov011_022804a4();
    Main_SetTransferPoll(func_ov011_02273f90);
    func_ov011_0227a370();
    func_ov011_02277f08();
    func_ov011_0227a730();
    func_ov011_0227a38c();
    func_ov011_02276610();
    func_ov011_022738ac(0);
    func_ov011_022749e4(&work->unk9b8);
    func_ov000_021b8454();
    GX_DispOn();
    REG_DB_DISPCNT |= 0x10000;
    return 1;
}
