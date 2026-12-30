typedef unsigned char u8;
typedef unsigned int u32;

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

typedef struct {
    u8 pad0[0x49c];
    u32 unk49C_0 : 8;
    u32 unk49C_8 : 4;
    u32 unk49C_12 : 1;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;
extern Ov000Unk *data_ov015_0226b018[4];
extern unsigned int func_ov000_021b8cb0(Ov000Unk *obj);

int func_ov015_02260cd0(void) {
    int index = data_ov015_0226b4a8.unk49C_0;
    Ov000Unk *obj = data_ov015_0226b018[index];

    if (index == 0xff) {
        return 0;
    }
    return func_ov000_021b8cb0(obj) == 1;
}
