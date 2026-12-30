typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x32c];
    u32 unk32c_0 : 19;
    u32 unk32c_19 : 8;
    u32 unk32c_27 : 5;
} UnkStruct_0227d6c8;

typedef struct {
    u8 pad0[0x232c];
    u32 unk232c_0 : 19;
    u32 unk232c_19 : 8;
    u32 unk232c_27 : 5;
} UnkStruct_0227b6c8;

extern UnkStruct_0227d6c8 data_ov011_0227d6c8;
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern int func_ov011_022686f4(int value);
extern int func_ov011_0226884c(int value);
extern int func_ov011_02268374(int value);
extern void func_ov011_02267a38(void);

void func_ov011_022676d0(void) {
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;
    int value = data_ov011_0227d6c8.unk32c_19;
    int flags = 0;

    if (value != 0) {
        flags |= func_ov011_022686f4(value);
        flags |= func_ov011_0226884c(value) << 1;
        flags |= func_ov011_02268374(value) << 2;
        if (flags == 7) {
            value = 0;
        } else {
            value++;
        }
    }
    ptr->unk232c_19 = (u8)value;
    func_ov011_02267a38();
}
