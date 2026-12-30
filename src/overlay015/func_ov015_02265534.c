typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x24];
    u8 unk24[0x3c];
    u32 unk60_0 : 4;
    u32 unk60_4 : 4;
    u32 unk60_8 : 3;
    u32 unk60_11 : 8;
    u32 unk60_19 : 8;
    int unk64;
    u32 unk68_0 : 9;
    u32 unk68_9 : 2;
    u32 unk68_11 : 8;
    u32 unk68_19 : 8;
    u8 pad6C[4];
    char *unk70;
} UnkStruct;

typedef struct {
    u8 pad0[0x1494];
    u32 unk1494_0 : 5;
    u32 unk1494_5 : 21;
    u32 unk1494_26 : 5;
} Ov015Work;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef union {
    struct {
        u32 attr01;
        u16 attr2;
        u16 unk6;
    } raw;
    struct {
        u32 y : 8;
        u32 rsMode : 2;
        u32 objMode : 2;
        u32 mosaic : 1;
        u32 colorMode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rsParam : 5;
        u32 size : 2;
        u32 charNo : 10;
        u32 priority : 2;
        u32 palette : 4;
        u32 unk6 : 16;
    } bits;
} OamAttr;

extern UnkStruct data_ov015_0226b9c4;
extern Ov015Work data_ov015_0226a4a8;
extern HeapInfo data_02096f64;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *p);
extern char *GameText_Get(int id);
extern char *func_ov000_021c2c00(char *text);
extern void func_ov015_02265784(char *text);
extern int func_02000b40(void *arg0);
extern void *func_020060f0(int arg0, int arg1);

static inline void Free(void *p) {
    func_02007320(p);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, p);
}

void func_ov015_02265534(void) {
    Ov015Work *state = &data_ov015_0226a4a8;
    UnkStruct *work = &data_ov015_0226b9c4;
    int timer = work->unk64;
    int i;
    int y;
    int x;

    if (timer == 0) {
        u32 id = state->unk1494_26;

        if (work->unk60_11 != id && id <= 7) {
            work->unk60_11 = id;
            if (work->unk70 != 0) {
                Free(work->unk70);
            }
            work->unk70 = func_ov000_021c2c00(GameText_Get(state->unk1494_0 * 9 + (state->unk1494_26 + 0x2f0)));
            func_ov015_02265784(work->unk70);
            if (work->unk70 != 0) {
                Free(work->unk70);
                work->unk70 = 0;
            }
        }
        work->unk60_19 = 0xff;
    }
    timer++;
    if (timer > 0x1ff) {
        timer = 0;
    }
    work->unk64 = timer;
    y = 0xcc - work->unk68_9 * 8;
    x = 0x102 - (work->unk64 & 0x1ff);
    func_02000b40(work->unk24);
    for (i = 0; i < 16; i++) {
        OamAttr *oam = func_020060f0(2, 0x11);

        oam->raw.attr01 = 0;
        oam->raw.attr2 = 0;
        oam->bits.shape = 1;
        oam->bits.size = 1;
        oam->bits.charNo = (0x80 + i * 4) >> 2;
        oam->bits.palette = 1;
        oam->bits.priority = 0;
        oam->bits.x = x + i * 32 % 256;
        oam->bits.y = y + i / 8 * 8;
    }
}
