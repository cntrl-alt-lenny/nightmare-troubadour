typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int x, y, z;
} Vec;

struct MtxFx33 {
    int m[9];
};

typedef struct {
    int unk0;
} UnkData;

typedef struct {
    UnkData *unk0;
} Unk;

typedef struct {
    int unk0[2][2][5];
} IndexTable;

typedef struct {
    u8 pad0[0x74];
    void *unk74;
    u8 pad78[0xaf8];
    Unk *unkB70[4];
    u8 padB80[0x8c0];
    int unk1440;
    int unk1444;
    u8 pad1448[8];
    int unk1450;
    int unk1454;
    u8 pad1458[0x3c];
    u32 unk1494_0 : 5;
    u32 unk1494_5 : 13;
    u32 unk1494_18 : 8;
    u32 unk1494_26 : 6;
    u8 pad1498[0x14];
    u32 unk14AC_0 : 2;
    u32 unk14AC_2 : 2;
    u32 unk14AC_4 : 28;
} Ov015Work;

typedef struct {
    u8 pad0[0x450];
    int unk450;
    int unk454;
    u8 pad458[0x3c];
    u32 unk494_0 : 5;
    u32 unk494_5 : 13;
    u32 unk494_18 : 8;
    u32 unk494_26 : 6;
} Ov015State;

extern const Vec data_ov015_02269cdc;
extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;
extern IndexTable data_ov015_02269ecc;
struct G3dModel;
extern void func_0203aad4(struct G3dModel *model, int value);
extern int func_ov015_02261a1c(void);
extern int func_ov015_02261280(void);
extern int func_ov015_02260418(void);
extern int func_ov015_02264538(int *x, int *y);
extern int func_ov015_02261298(int keys, int speed, int *dx, int *dy);
extern int func_ov015_02264688(int *x, int *y);
extern int func_ov015_022654e4(void);
extern void func_ov000_021b8c74(Unk *obj, int value);
extern void func_ov015_0226390c(int arg0, int arg1);
extern int func_ov000_021b8c68(Unk *obj);
extern int func_ov000_021b8c54(Unk *obj);
extern void func_ov015_022648d4(int x, int y, int width, int height, Vec *out, int noMargin);
extern void func_ov000_021b9c94(int *m, int *v);
extern void func_ov015_022642d8(int index, Vec *scale, Vec *pos, const struct MtxFx33 *rotation);

void func_ov015_02263454(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    Vec scale = data_ov015_02269cdc;
    Vec angle = {0, 0, 0};
    int held = 0;
    int next;
    int alpha = data_ov015_0226b4a8.unk494_18;
    int x = data_ov015_0226b4a8.unk450 >> 12;
    int y = data_ov015_0226b4a8.unk454 >> 12;
    Vec pos;
    struct MtxFx33 rotation;
    int touchX;
    int touchY;
    int state;
    int prev;
    int i;

    if (alpha < 0xff) {
        if (alpha < 0xef) {
            alpha += 8;
        } else {
            alpha = 0xff;
        }
        scale.z = scale.x = (0x10 - alpha * 16 / 255) << 12;
        func_0203aad4(work->unk74, 0x1f - alpha * 31 / 255);
    }

    if (func_ov015_02261a1c() == 0 && func_ov015_02261280() == 0 && func_ov015_02260418() == 0) {
        if (func_ov015_02264538(&touchX, &touchY)) {
            int *dx = &work->unk1440;
            int *dy = &work->unk1444;
            int keys = 0;

            touchX >>= 12;
            touchY >>= 12;
            if (touchX > x) {
                keys |= 0x10;
            } else if (touchX < x) {
                keys |= 0x20;
            }
            if (touchY > y) {
                keys |= 0x80;
            } else if (touchY < y) {
                keys |= 0x40;
            }
            if ((touchX - x < 0 ? -(touchX - x) : touchX - x) < 2) {
                keys &= ~0x30;
                *dx = 0;
            }
            if ((touchY - y < 0 ? -(touchY - y) : touchY - y) < 2) {
                keys &= ~0xc0;
                *dy = 0;
            }
            func_ov015_02261298(keys, 0x2000, dx, dy);
            func_ov015_02264688(&work->unk1450, &work->unk1454);
        }
    }

    if (func_ov015_02264538(&touchX, &touchY)) {
        held = 1;
    }
    state = work->unk14AC_2;
    if (held || state != 0) {
        next = 3;
    } else {
        next = func_ov015_022654e4();
    }
    prev = work->unk14AC_0;
    if (prev != next) {
        if (next == 3) {
            switch (state) {
            case 0:
                for (i = 0; i < 2; i++) {
                    IndexTable table = data_ov015_02269ecc;
                    int index = table.unk0[data_ov015_0226b4a8.unk494_0][i][3];
                    Unk *obj = work->unkB70[index];

                    if (index != -1) {
                        func_ov000_021b8c74(obj, 0);
                    }
                }
                func_ov015_0226390c(next + 1, prev);
                state++;
                break;
            case 1: {
                Unk *objs[2];
                int i;

                for (i = 0; i < 2; i++) {
                    IndexTable table = data_ov015_02269ecc;
                    int index = table.unk0[data_ov015_0226b4a8.unk494_0][i][4];

                    objs[i] = work->unkB70[index];
                    if (func_ov000_021b8c68(objs[0]) == func_ov000_021b8c54(objs[0]) - 0x1000) {
                        if (index != -1) {
                            func_ov000_021b8c74(objs[i], 0);
                        }
                        state = 0;
                    }
                }
                if (state == 0) {
                    func_ov015_0226390c(next, next + 1);
                    work->unk14AC_0 = next;
                }
                break;
            }
            }
            work->unk14AC_2 = (u8)state;
        } else {
            func_ov015_0226390c(next, prev);
            work->unk14AC_0 = next;
            work->unk14AC_2 = 0;
        }
    }

    func_ov015_022648d4(x, y, 0x200, 0x200, &pos, 0);
    func_ov000_021b9c94(rotation.m, &angle.x);
    func_ov015_022642d8(0, &scale, &pos, &rotation);
    work->unk1494_18 = (u8)alpha;
}
