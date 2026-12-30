typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xbc4];
    u32 unkBC4_0 : 17;
    u32 unkBC4_17 : 8;
    u32 unkBC4_25 : 7;
    u8 unkBC8;
    u8 unkBC9;
    u8 unkBCA;
    u8 unkBCB;
    u32 unkBCC_0 : 8;
    u32 unkBCC_8 : 1;
    u32 unkBCC_9 : 8;
    u32 unkBCC_17 : 8;
    u32 unkBCC_25 : 7;
} Unk0226ba90;

struct SoundEntry;

extern Unk0226ba90 data_ov015_0226ba90;
extern u8 data_ov015_0226bf10[];

extern int func_ov015_022673dc(void);
extern int func_ov000_021b6bc8(void *);
extern void func_ov015_02268c5c(int arg0);
extern void func_ov015_022684dc(int arg0, int arg1, int arg2, int arg3);
extern void func_ov015_0226713c(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov015_02268328(int force) {
    Unk0226ba90 *work = &data_ov015_0226ba90;
    int row = func_ov015_022673dc();
    int top = func_ov000_021b6bc8(data_ov015_0226bf10);
    int scrolled = 0;
    int moved = 0;

    if (work->unkBC9 != top) {
        work->unkBC9 = top;
        scrolled = 1;
    }
    if (row != 0) {
        work->unkBCA = row;
        work->unkBC4_17 = work->unkBCA - 1 + top;
        work->unkBCC_17 = 0;
    }
    if (work->unkBC8 != work->unkBC4_17) {
        work->unkBC8 = work->unkBC4_17;
        moved = 1;
        work->unkBCC_8 = 0;
    }
    if (work->unkBC4_17 < top || work->unkBC4_17 > top + (work->unkBCC_0 < 6 ? work->unkBCC_0 : 6) - 1) {
        work->unkBCA = 0;
    } else {
        work->unkBCA = work->unkBC4_17 - top + 1;
    }
    if (scrolled || force) {
        func_ov015_02268c5c(0xc);
        func_ov015_022684dc(0xc, top, work->unkBC4_17, 0);
        func_ov015_0226713c();
    }
    if ((row != work->unkBCB && work->unkBCA != 0 && row != 0) || force || moved) {
        work->unkBCC_8 = 0;
        work->unkBCB = row;
        func_ov015_02268c5c(3);
        func_ov015_022684dc(3, top, work->unkBC4_17, 0);
        func_ov015_0226713c();
        Sound_PlayEffect(0x4c, -1, 0, 1);
    }
}
