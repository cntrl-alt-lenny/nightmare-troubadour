typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 4;
    u32 unk0_4 : 28;
    int unk4;
    int unk8;
} Entry;

typedef struct {
    char pad0[0x9f4];
    u32 unk9f4_0 : 16;
    u32 unk9f4_16 : 3;
    u32 unk9f4_19 : 13;
} Ov011_0227906c;

typedef struct {
    char pad0[0xc9f0];
    u32 unkc9f0_0 : 4;
    u32 unkc9f0_4 : 4;
    u32 unkc9f0_8 : 24;
} Ov011_0226d06c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;
extern Entry *func_ov000_021be924(int index);
extern u32 func_ov000_021bd090(void);
extern void func_ov000_021bce5c(u32 value);
extern void func_ov000_021bde20(int mode, int index, int arg2);
extern void func_ov000_021bb868(int index);
extern void func_ov011_0226554c(void);

void func_ov011_022630c8(void)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int index = data_ov011_0227906c.unk9f4_16 - 1;
    int mode = func_ov000_021be924(index)->unk0_0;
    u32 value;

    if (mode == 0) {
        mode = 1;
    }
    work->unkc9f0_4 = 1;
    value = func_ov000_021bd090();
    if (value != 0) {
        func_ov000_021bce5c(value);
    }
    func_ov000_021bde20(mode, index, 0);
    func_ov000_021bb868(index);
    func_ov011_0226554c();
}
