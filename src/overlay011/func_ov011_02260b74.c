typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xc9ea];
    short unkc9ea;
    int unkc9ec_0 : 16;
    u32 unkc9ec_16 : 4;
    u32 unkc9ec_20 : 4;
    u32 unkc9ec_24 : 4;
    u32 unkc9ec_28 : 4;
    u8 padc9f0[4];
    u32 unkc9f4_0 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 13;
    int unkc9f8[5];
} Ov011_0226d06c;

typedef struct {
    u8 pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

struct SoundEntry;

extern Ov011_0226d06c data_ov011_0226d06c;
extern Unk02094c60 data_02094c60;
extern int data_ov011_0226c2e4[];

extern unsigned int Touch_IsHeld(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_ov011_02261b54(void);
extern void func_ov011_02261b80(void);
extern int func_ov011_02264ba4(int from, int index, int to);
extern void func_ov011_02264cec(void);
extern void func_ov011_022618a8(void);

void func_ov011_02260b74(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int index;

    if (Touch_IsHeld()) {
        work->unkc9ec_16 = 2;
        func_ov011_02261b54();
        Sound_PlayEffect(0x46, -1, 0, 1);
    } else if (data_02094c60.unk44 & 1) {
        work->unkc9ec_16 = 2;
        func_ov011_02261b54();
        if (func_ov011_02264ba4(work->unkc9f4_16 - 1, work->unkc9ec_0 + work->unkc9ea * 8,
                                work->unkc9ec_24 - 1)) {
            func_ov011_02264cec();
            Sound_PlayEffect(0x33, -1, 0, 1);
        } else {
            Sound_PlayEffect(0x46, -1, 0, 1);
        }
    } else if (data_02094c60.unk44 & 2) {
        work->unkc9ec_16 = 2;
        func_ov011_02261b54();
        Sound_PlayEffect(0x46, -1, 0, 1);
    } else if (data_ov011_0226c2e4[0x350] == 0) {
        if (data_02094c60.unk46 & 0x40) {
            index = work->unkc9ec_24;
            do {
                if (index > 1) {
                    index--;
                } else {
                    index = 5;
                }
            } while (index == work->unkc9f4_16 || work->unkc9f8[index - 1] == 0);
            work->unkc9ec_24 = index;
            func_ov011_02261b80();
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x80) {
            index = work->unkc9ec_24;
            do {
                if (index < 5) {
                    index++;
                } else {
                    index = 1;
                }
            } while (index == work->unkc9f4_16 || work->unkc9f8[index - 1] == 0);
            work->unkc9ec_24 = index;
            func_ov011_02261b80();
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
    }
    func_ov011_022618a8();
}
