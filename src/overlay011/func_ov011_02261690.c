typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xc9ea];
    s16 unkc9ea;
    s16 unkc9ec;
    u8 padc9ee[6];
    u32 unkc9f4_0 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 6;
    u32 unkc9f4_25 : 3;
    u32 unkc9f4_28 : 1;
    u32 unkc9f4_29 : 1;
    u32 unkc9f4_30 : 2;
    int unkc9f8[5];
} Ov011_0226d06c;

struct SoundEntry;

extern Ov011_0226d06c data_ov011_0226d06c;

extern int func_ov011_02262fe0(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov011_02261690(void) {
    Ov011_0226d06c *data = &data_ov011_0226d06c;
    int index;
    int start;

    if (func_ov011_02262fe0() != 0) {
        return;
    }
    index = data->unkc9f4_16;
    start = index;
    do {
        if (index < 5) {
            index++;
        } else {
            index = 1;
        }
    } while (index == start || data->unkc9f8[index - 1] == 0);
    data->unkc9f4_16 = index;
    data->unkc9ea = 0;
    data->unkc9ec = 0;
    data->unkc9f4_28 = 1;
    Sound_PlayEffect(0x35, -1, 0, 1);
}
