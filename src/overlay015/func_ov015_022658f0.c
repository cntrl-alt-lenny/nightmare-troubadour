typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x68];
    u32 unk68_0 : 11;
    u32 unk68_11 : 8;
    u32 unk68_19 : 8;
    u32 unk68_27 : 5;
} UnkStruct;

extern UnkStruct data_ov015_0226b9c4;

int func_ov015_022658f0(void) {
    UnkStruct *work = &data_ov015_0226b9c4;

    if (work->unk68_19 != 0 && work->unk68_19 != 0x40) {
        return 1;
    }
    return 0;
}
