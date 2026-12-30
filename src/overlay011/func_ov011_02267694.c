typedef unsigned int u32;

typedef struct {
    unsigned char pad0[0x32c];
    u32 unk32c_0 : 19;
    u32 unk32c_19 : 8;
    u32 unk32c_27 : 5;
} UnkStruct_0227d6c8;

typedef struct {
    unsigned char pad0[0x2330];
    u32 unk2330;
} UnkStruct_0227b6c8;

extern UnkStruct_0227d6c8 data_ov011_0227d6c8;
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern void func_ov011_022676d0(void);

void func_ov011_02267694(void) {
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;

    if (data_ov011_0227d6c8.unk32c_19 == 10) {
        ptr->unk2330 &= ~0x100;
    }
    func_ov011_022676d0();
}
