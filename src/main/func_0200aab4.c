typedef unsigned char u8;

typedef struct Object3d {
    u8 pad0[0xa94];
    void *unka94;
    int unka98;
    u8 pada9c[0x2cc];
} Object3d;

extern Object3d *func_0200ab2c(void *model, Object3d *parent);
extern Object3d *func_0200ad58(Object3d *object);
extern int func_0200a2a8(Object3d *object, int unk1, int unk2, int unk3);

Object3d *func_0200aab4(void *model, Object3d *parent, void *tracks, int mode) {
    Object3d *object = func_0200ab2c(model, parent);
    Object3d *active;

    if (object == 0) {
        return 0;
    }
    if (mode != 1) {
        return object;
    }
    active = func_0200ad58(object);
    if (active != 0 && tracks != 0) {
        active->unka94 = tracks;
        active->unka98 = mode;
        func_0200a2a8(active, 0, 0, 0);
        func_0200a2a8(active, 1, 0, 0);
    }
    return active;
}
