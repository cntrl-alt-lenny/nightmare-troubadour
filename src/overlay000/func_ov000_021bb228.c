typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xbc];
    int unkBC, unkC0;
    int unkC4, unkC8;
    u8 padCC[4];
    u32 unkD0 : 8;
    u32 unkD1 : 8;
    u32 unkD2_0 : 1;
    u32 unkD2_1 : 1;
    u32 unkD2_2 : 1;
    u32 unkD2_3 : 1;
} Object;

extern short gSinCosTable[];

extern u32 func_ov000_021bb6a4(Object *obj);
extern void func_ov000_021ba384(Object *obj, int x, int y);
extern int func_ov000_021bb6f0(void);
/* Its definition is written as void (void), but the result is tested here. */
extern int func_ov000_021bb6c0(Object *obj);
extern void func_ov000_021bb434(Object *obj);
extern int func_ov000_021ba1c8(Object *obj);

static inline int FixedMul(int a, int b) {
    return (int)(((long long)a * b + 0x800) >> 12);
}

int func_ov000_021bb228(Object *obj) {
    if (func_ov000_021bb6a4(obj)) {
        if (obj->unkD1 != 0) {
            int time = obj->unkD1 - obj->unkD0;
            int scale;

            if (time < 0) {
                time = 0;
            }
            scale = gSinCosTable[(((0xff - time) * 64) >> 4) * 2];
            func_ov000_021ba384(obj, obj->unkC4 + FixedMul(obj->unkBC, scale),
                                obj->unkC8 + FixedMul(obj->unkC0, scale));
            obj->unkD1 = time;
        }
        if (!func_ov000_021bb6f0() && func_ov000_021bb6c0(obj) && !obj->unkD2_0) {
            func_ov000_021bb434(obj);
        }
    }
    func_ov000_021ba1c8(obj);
    return 0;
}
