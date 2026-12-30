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
typedef struct {
    int unk0;
} UnkData;

typedef struct {
    UnkData *unk0;
    unsigned int unk4_0 : 1;
    unsigned int unk4_1 : 2;
    unsigned int unk4_3 : 1;
    int unk8;
} Ov000Unk;

extern Ov000Unk *data_ov015_0226b018[4];

Ov000Unk *func_ov015_02260ca0(int index) {
    return data_ov015_0226b018[data_ov015_022697b4[data_ov015_0226b4a8.unk494_0][index].unk0];
}
