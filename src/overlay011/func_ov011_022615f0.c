typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9f4];
    u32 unk9f4_0 : 16;
    u32 unk9f4_16 : 3;
    u32 unk9f4_19 : 13;
} Ov011_0227906c;

typedef struct {
    u8 pad0[0xc9ec];
    u32 unkc9ec_0 : 16;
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

struct SoundEntry;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

extern void func_ov011_02261b9c(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov011_022615f0(void) {
    Ov011_0226d06c *data = &data_ov011_0226d06c;
    int index = data_ov011_0227906c.unk9f4_16;

    do {
        if (index < 5) {
            index++;
        } else {
            index = 1;
        }
    } while (index == data->unkc9f4_16 || data->unkc9f8[index - 1] == 0);
    data->unkc9ec_24 = index;
    func_ov011_02261b9c();
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
