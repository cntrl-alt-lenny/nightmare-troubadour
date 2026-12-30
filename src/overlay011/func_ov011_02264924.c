typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xc4];
    int unkc4;
    int unkc8;
    u32 unkcc;
    u32 unkd0_0 : 8;
    u32 unkd0_8 : 8;
    u32 unkd0_16 : 1;
    u32 unkd0_17 : 1;
    u32 unkd0_18 : 14;
    int unkd4;
    int unkd8;
} Object;

typedef struct {
    u8 pad0[0xc9ea];
    s16 unkc9ea;
    s16 unkc9ec;
    u8 padc9ee[6];
    u32 unkc9f4_0 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 3;
    u32 unkc9f4_22 : 3;
    u32 unkc9f4_25 : 3;
    u32 unkc9f4_28 : 1;
    u32 unkc9f4_29 : 1;
    u32 unkc9f4_30 : 2;
} Ov011_0226d06c;

struct SoundEntry;

extern Ov011_0226d06c data_ov011_0226d06c;

extern u32 func_ov000_021bb6e8(Object *obj);
extern int func_ov011_02262fe0(void);
extern int func_ov000_021bb594(void *self);
extern void Touch_GetPoint(int *x, int *y);
/* The sources of some of these declare fewer parameters, but the registers
   are set here and handed on. */
extern void func_ov000_021bb648(Object *obj, int *x, int *y);
extern void func_ov000_021bb670(Object *obj, int x, int y);
extern void func_ov000_021bb5d8(Object *obj, int value);
extern int func_ov000_021bb710(Object *obj, int value);
extern void func_ov000_021bb700(int arg0);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_02006590(void);
extern u32 func_ov011_02263088(void);
extern u32 func_ov011_02263070(void);
extern Object *func_ov000_021bb730(void);
extern int func_ov011_02264ba4(int from, int index, int to);
extern void func_ov011_02264cec(void);

void func_ov011_02264924(Object *obj) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int held = obj->unkd0_17;
    int x;
    int y;
    int objX;
    int objY;

    if (func_ov000_021bb6e8(obj)) {
        return;
    }
    if (work->unkc9f4_29) {
        return;
    }
    if (func_ov011_02262fe0()) {
        return;
    }
    if (func_ov000_021bb594(obj)) {
        Touch_GetPoint(&x, &y);
        x <<= 12;
        y <<= 12;
        if (!held) {
            int index;

            func_ov000_021bb648(obj, &objX, &objY);
            obj->unkd4 = x - objX;
            obj->unkd8 = y - objY;
            obj->unkc4 = objX;
            obj->unkc8 = objY;
            func_ov000_021bb700(1);
            index = (u16)(obj->unkcc >> 16);
            if (index != work->unkc9ec + work->unkc9ea * 8) {
                Sound_PlayEffect(0x4c, -1, 0, 1);
            }
            work->unkc9ea = index / 8;
            work->unkc9ec = index % 8;
        }
        if (func_02006590()) {
            int to;
            int from;
            u32 value;

            func_ov000_021bb700(0);
            func_ov000_021bb5d8(obj, 0x69);
            func_ov000_021bb710(obj, 0x1f);
            to = func_ov011_02263088() - 1;
            from = func_ov011_02263070() - 1;
            value = func_ov000_021bb730()->unkcc;
            if (to != -1 && from != to) {
                if (func_ov011_02264ba4(from, (u16)(value >> 16), to)) {
                    func_ov011_02264cec();
                    Sound_PlayEffect(0x33, -1, 0, 1);
                } else {
                    Sound_PlayEffect(0x46, -1, 0, 1);
                    func_ov000_021bb670(obj, obj->unkc4, obj->unkc8);
                }
            } else {
                func_ov000_021bb670(obj, obj->unkc4, obj->unkc8);
            }
        } else {
            func_ov000_021bb670(obj, x - obj->unkd4, y - obj->unkd8);
            func_ov000_021bb5d8(obj, 0xa);
            func_ov000_021bb710(obj, 0x10);
        }
        obj->unkd0_17 = 1;
    } else {
        obj->unkd0_17 = 0;
    }
}
