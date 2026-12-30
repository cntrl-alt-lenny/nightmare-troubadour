typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x494];
    u32 unk494_0 : 5;
} Ov015State;

typedef struct {
    u8 unk0;
    u8 pad1[3];
} Ov015Entry;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Entry data_ov015_022697b4[][2];
extern void *data_ov015_0226b018[];

void *func_ov015_02260ca0(int index) {
    return data_ov015_0226b018[data_ov015_022697b4[data_ov015_0226b4a8.unk494_0][index].unk0];
}
