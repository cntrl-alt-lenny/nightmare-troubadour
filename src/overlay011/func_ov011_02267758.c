typedef unsigned int u32;

typedef struct {
    unsigned char pad0[0xdc];
} Ov000Unk;

typedef struct {
    unsigned char pad0[0xd74];
    u32 unkd74_0 : 1;
    u32 unkd74_1 : 4;
    u32 unkd74_5 : 4;
    u32 unkd74_9 : 23;
} UnkStruct_0227c6c8;

typedef struct {
    unsigned char pad0[0x1d74];
    u32 unk1d74_0 : 1;
    u32 unk1d74_1 : 4;
    u32 unk1d74_5 : 4;
    u32 unk1d74_9 : 23;
    unsigned char pad1d78[0x380];
    Ov000Unk unk20f8;
} UnkStruct_0227b6c8;

extern UnkStruct_0227c6c8 data_ov011_0227c6c8;
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern void func_ov000_021bb6b4(Ov000Unk *obj, unsigned int value);

void func_ov011_02267758(void) {
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;

    if (data_ov011_0227c6c8.unkd74_1 == 1 && ptr->unk1d74_5 == 0) {
        return;
    }
    func_ov000_021bb6b4(&ptr->unk20f8, 0);
}
