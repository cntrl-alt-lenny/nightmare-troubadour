typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;

struct SoundEntry;

typedef struct {
    u8 pad0[0xc2b8];
    u8 unkc2b8[0x720];
    int unkc9d8;
    int unkc9dc;
    u8 padc9e0[4];
    u32 unkc9e4_0 : 1;
    u32 unkc9e4_1 : 4;
    int unkc9e4_5 : 16;
    u32 unkc9e4_21 : 11;
    s16 unkc9e8;
    s16 unkc9ea;
    u8 padc9ec[8];
    u32 unkc9f4_0 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 3;
    u32 unkc9f4_22 : 3;
    u32 unkc9f4_25 : 3;
    u32 unkc9f4_28 : 1;
    u32 unkc9f4_29 : 3;
} Ov011_0226d06c;

extern Ov011_0226d06c data_ov011_0226d06c;

extern unsigned int Touch_IsHeld(void);
extern void Touch_GetPoint(int *x, int *y);
extern unsigned int Touch_IsPressed(void);
extern int func_ov000_021bc994(int id);
extern int func_ov000_021b6bc8(void *);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_02006590(void);
extern u32 func_ov011_02263088(void);
extern u32 func_ov011_02263070(void);
extern int func_ov000_021bcdf0(int id, int index);
extern int func_ov011_02264ba4(int from, int index, int to);
extern int func_ov000_021bc7e0(int arg0, int arg1);
extern void func_ov011_02264cec(void);

void func_ov011_02260850(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int x;
    int y;

    if (Touch_IsHeld()) {
        int row;
        int count;
        int index;

        Touch_GetPoint(&x, &y);
        if (x < work->unkc9d8) {
            return;
        }
        if (x >= work->unkc9d8 + 0xc0) {
            return;
        }
        if (y < work->unkc9dc) {
            return;
        }
        if (y >= work->unkc9dc + 0x90) {
            return;
        }
        if (!Touch_IsPressed()) {
            return;
        }
        row = (y - work->unkc9dc) / 0x24 + 1;
        count = func_ov000_021bc994(work->unkc9f4_16 - 1);
        if (count < row + func_ov000_021b6bc8(work->unkc2b8)) {
            return;
        }
        work->unkc9e4_0 = 1;
        work->unkc9e4_1 = row;
        work->unkc9e4_5 = work->unkc9d8 - x;
        work->unkc9e8 = work->unkc9dc + (work->unkc9e4_1 - 1) * 0x24 - y;
        index = func_ov000_021b6bc8(work->unkc2b8) + work->unkc9e4_1 - 1;
        if (work->unkc9ea != index) {
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        work->unkc9ea = index;
    } else {
        int to;
        int from;
        int index;
        int card;
        void *list;

        if (!func_02006590()) {
            return;
        }
        if (!work->unkc9e4_0) {
            return;
        }
        to = func_ov011_02263088() - 1;
        from = func_ov011_02263070() - 1;
        work->unkc9e4_0 = 0;
        if (to == -1) {
            return;
        }
        if (to == from) {
            return;
        }
        if (work->unkc9f4_22 == 0) {
            return;
        }
        list = work->unkc2b8;
        if (to == -1) {
            return;
        }
        if (from == to) {
            return;
        }
        index = work->unkc9e4_1 - 1 + func_ov000_021b6bc8(list);
        card = func_ov000_021bcdf0(from, index);
        if (func_ov011_02264ba4(from, index, to)) {
            func_ov000_021bc7e0(from, card);
            func_ov011_02264cec();
            Sound_PlayEffect(0x33, -1, 0, 1);
        } else {
            Sound_PlayEffect(0x46, -1, 0, 1);
        }
    }
}
