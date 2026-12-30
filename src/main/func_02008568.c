typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 29;
    char pad8[0xc50];
    int unkc58;
    char padc5c[0x38];
} Struct_02096fa8;

typedef struct {
    char pad0[0xf4];
    unsigned short unkf4;
} Unk_020974a8;

extern Struct_02096fa8 data_02096fa8;
extern Unk_020974a8 data_020974a8;
extern void MI_CpuFill8(void *dst, u8 value, u32 size);
extern void func_02019240(void);
extern void func_02007e64(void);
extern int func_020085dc(void);
extern void func_02008664(void);
extern void func_02010d84(void);

void func_02008568(void) {
    MI_CpuFill8(&data_02096fa8, 0, sizeof(data_02096fa8));
    func_02019240();
    func_02007e64();
    data_020974a8.unkf4 = 1;
    data_02096fa8.unk4_0 = func_020085dc();
    func_02008664();
    data_02096fa8.unkc58 = -1;
    func_02010d84();
}
