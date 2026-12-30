typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int x, y, z;
} Vec;

typedef Vec Vec3;

typedef struct {
    void *unk0;
    int unk4;
    int unk8;
    Vec3 unkC;
    u32 unk18_0 : 1;
    u32 unk18_1 : 1;
    u32 unk18_2 : 1;
    u32 unk18_3 : 8;
    u32 unk18_11 : 8;
    u32 unk18_19 : 13;
    u32 unk1C_0 : 8;
    u32 unk1C_8 : 4;
    u32 unk1C_12 : 1;
    u32 unk1C_13 : 8;
    u32 unk1C_21 : 1;
    u32 unk1C_22 : 1;
    u32 unk1C_23 : 8;
    u32 unk1C_31 : 1;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
} Unk02263ca4;

typedef struct {
    u8 pad0[0x1448];
    int unk1448;
    int unk144C;
    u8 pad1450[0x44];
    u32 unk1494_0 : 5;
} Ov015Work;

struct SoundEntry;

extern const Vec data_ov015_02269cd0;
extern Ov015Work data_ov015_0226a4a8;

extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int VEC_Distance(Vec3 *a, Vec3 *b);
extern void VEC_Subtract(const Vec3 *left, const Vec3 *right, Vec3 *result);
extern void VEC_Normalize(const Vec3 *v, Vec3 *out);
extern void func_ov015_022648d4(int x, int y, int width, int height, Vec *out, int noMargin);
extern void func_ov000_021b9c94(int *m, int *v);
extern int func_02019968(void);
extern int func_020190d8(int id);
extern void func_ov015_0226433c(int index, int resource, int value, Vec *scale, Vec *pos, int *rotation);
extern void func_ov015_022642d8(int index, Vec *scale, Vec *pos, int *rotation);
extern int func_ov015_02264b38(int id);
extern void func_ov015_022643b4(int arg0, int x, int y);

static inline void Vec3_Set(Vec3 *vec, int x, int y, int z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void func_ov015_02263de8(Unk02263ca4 *obj, Vec *src, int hidden) {
    Ov015Work *work;
    Vec scale = data_ov015_02269cd0;
    Vec3 angle = {0, 0, 0};
    Vec pos;
    int rotation[9];
    Vec3 cur;
    Vec3 dir;
    int timer;
    int phase;
    int speed;
    int id;

    timer = obj->unk1C_0;
    phase = obj->unk1C_8;
    work = &data_ov015_0226a4a8;
    speed = 0x80 / (phase * 2);
    id = obj->unk20;
    if (timer == 0 && phase == 0) {
        Sound_PlayEffect(0x4b, -1, 0, 1);
    }
    timer += 8;
    if (timer > 0xff) {
        timer = 0xff;
    }
    if (obj->unk18_0) {
        Vec3_Set(&cur, obj->unk4, obj->unk8, 0);
        if (VEC_Distance(&cur, &obj->unkC) > 0x5000) {
            VEC_Subtract(&obj->unkC, &cur, &dir);
            VEC_Normalize(&dir, &dir);
            src->x = cur.x + dir.x * 5;
            src->y = cur.y + dir.y * 5;
            obj->unk4 = src->x;
            obj->unk8 = src->y;
        } else {
            obj->unk4 = obj->unkC.x;
            obj->unk8 = obj->unkC.y;
            obj->unk18_0 = 0;
            obj->unk18_1 = 1;
        }
    }
    func_ov015_022648d4(src->x >> 12, src->y >> 12, 0x200, 0x200, &pos, 0);
    if (phase < 4) {
        if (phase == 0) {
            pos.y = (speed * timer - timer * timer / 2) * 0xa000 / 0x2000 - 0x5000;
            if (pos.y < 0 && timer > 0x80) {
                timer = 0;
                pos.y = 0;
                phase++;
            }
        } else {
            pos.y = (speed * timer - timer * timer / 2) * 0x5000 / 0x2000;
            if (pos.y < 0 && timer >= speed) {
                timer = 0;
                pos.y = 0;
                phase++;
            }
        }
    } else {
        pos.y = 0;
    }
    func_ov000_021b9c94(rotation, &angle.x);
    if (!hidden) {
        if (func_02019968() && obj->unk21 == 0) {
            int resource = 0;

            switch (work->unk1494_0) {
            case 0:
                resource = 0x27;
                break;
            case 1:
                resource = 0x1f;
                break;
            }
            func_ov015_0226433c(0x12, resource, func_020190d8(id) << 12, &scale, &pos, rotation);
        }
        func_ov015_022642d8(3, &scale, &pos, rotation);
        if (obj->unk21 == 0 && obj->unk1C_22 && obj->unk1C_21) {
            if (obj->unk1C_23 == 0xff) {
                obj->unk1C_23 = (u8)func_ov015_02264b38(id);
            }
            func_ov015_022643b4(obj->unk1C_23, (src->x - work->unk1448) >> 12, ((src->y - work->unk144C) >> 12) - 0x20);
        }
    }
    obj->unk1C_0 = timer;
    obj->unk1C_8 = phase;
}
