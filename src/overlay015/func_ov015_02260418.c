typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x490];
    u8 unk490;
    u8 unk491;
} Ov015State;

typedef struct {
    u8 pad0[0x18];
    u32 unk18_0 : 1;
    u32 unk18_1 : 1;
    u32 unk18_2 : 30;
    u32 unk1C_0 : 21;
    u32 unk1C_21 : 1;
    u32 unk1C_22 : 10;
    u8 pad20[4];
} Ov015Entry;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Entry data_ov015_0226b424[];

int func_ov015_02260418(void) {
    Ov015Entry *entries = data_ov015_0226b424;
    int i;

    for (i = data_ov015_0226b4a8.unk491; i < data_ov015_0226b4a8.unk490; i++) {
        if (entries[i].unk1C_21 && entries[i].unk18_0 && !entries[i].unk18_1) {
            return 1;
        }
    }
    return 0;
}
