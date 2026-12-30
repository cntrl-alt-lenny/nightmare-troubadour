typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x640];
    u32 unk640_0 : 9;
    u32 unk640_9 : 8;
    u32 unk640_17 : 1;
    u32 unk640_18 : 4;
    u32 unk640_22 : 10;
    u8 pad644[0xbc4 - 0x644];
    u32 unkBC4_0 : 17;
    u32 unkBC4_17 : 8;
    u32 unkBC4_25 : 7;
} Unk0226ba90;

extern Unk0226ba90 data_ov015_0226ba90;
extern u8 data_ov015_0226c0a0[];

void func_ov015_0226713c(void) {
    Unk0226ba90 *work = &data_ov015_0226ba90;

    if (work->unk640_9 != data_ov015_0226c0a0[work->unkBC4_17]) {
        work->unk640_18 = 1;
    }
}
