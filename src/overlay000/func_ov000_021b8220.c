typedef struct {
    int x;
    int y;
    int z;
} Vec;

typedef struct {
    Vec unk0;
    Vec unkc;
} View;

typedef struct {
    char pad0[0x3e];
    unsigned short unk3e;
} Unk0225a7fc;

typedef struct {
    char pad0[0x120];
    int unk120;
    int unk124;
    int unk128;
    short unk12c;
    short unk12e;
    short unk130;
    short unk132;
    short unk134;
    short unk136;
    short unk138;
    short unk13a;
    short unk13c;
    unsigned short unk13e;
    int unk140_0 : 4;
    unsigned int unk140_4 : 3;
    unsigned int unk140_7 : 1;
    void (*unk144)(unsigned short *arg0);
} Unk0225a6fc;

extern Unk0225a7fc data_ov000_0225a7fc;
extern Unk0225a6fc data_ov000_0225a6fc;
extern View data_ov000_0225a720;
extern View data_ov000_0225a774;
extern View data_ov000_0225a7c8;
extern const short gSinCosTable[];
extern void func_ov000_021b8668(int x, int y, int z);

#define COSINE(angle) gSinCosTable[((angle) >> 4) * 2 + 1]
/* The way done, 0 to 0x2000, by a cosine: slow at both ends. */
#define WAY(t) (COSINE(((t) + 0x100) << 7) + 0x1000)
#define MOVED(start, delta, t) ((start) + (((delta) * WAY(t)) >> 13))

void func_ov000_021b8220(void) {
    Unk0225a6fc *camera = &data_ov000_0225a6fc;
    View *view = &data_ov000_0225a720;
    View *start = &data_ov000_0225a774;
    View *delta = &data_ov000_0225a7c8;
    int t;
    short x, y, z;

    if (data_ov000_0225a7fc.unk3e == 0) {
        return;
    }
    switch (data_ov000_0225a6fc.unk140_0) {
    case 4:
        if (camera->unk144) {
            camera->unk144(&camera->unk13e);
        }
        return;
    }
    t = 0x100 - camera->unk13e;
    switch (camera->unk140_0) {
    case 1:
    case 2:
    case 4:
        x = (unsigned short)-camera->unk12c;
        y = (unsigned short)-camera->unk12e;
        z = camera->unk130;
        break;
    default:
        x = camera->unk12c;
        y = camera->unk12e;
        z = camera->unk130;
    }
    if (camera->unk138) {
        x = MOVED(camera->unk132, camera->unk138, t);
    }
    if (camera->unk13a) {
        y = MOVED(camera->unk134, camera->unk13a, t);
    }
    if (camera->unk13c) {
        z = MOVED(camera->unk136, camera->unk13c, t);
    }
    func_ov000_021b8668(x, y, z);
    if (camera->unk128) {
        camera->unk120 = (short)MOVED(camera->unk124, camera->unk128, t);
    }
    if (delta->unk0.x) {
        view->unk0.x = MOVED(start->unk0.x, delta->unk0.x, t);
    }
    if (delta->unk0.y) {
        view->unk0.y = MOVED(start->unk0.y, delta->unk0.y, t);
    }
    if (delta->unk0.z) {
        view->unk0.z = MOVED(start->unk0.z, delta->unk0.z, t);
    }
    if (delta->unkc.x) {
        view->unkc.x = MOVED(start->unkc.x, delta->unkc.x, t);
    }
    if (delta->unkc.y) {
        view->unkc.y = MOVED(start->unkc.y, delta->unkc.y, t);
    }
    if (delta->unkc.z) {
        view->unkc.z = MOVED(start->unkc.z, delta->unkc.z, t);
    }
    camera->unk13e -= 2;
}
