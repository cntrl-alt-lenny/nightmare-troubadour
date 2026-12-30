typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    int unk9B4;
    int unk9B8;
    u8 pad9BC[0x9dc - 0x9bc];
    int unk9DC;
    int unk9E0;
} Unk_0228204c;

extern Struct_02096fa8 data_02096fa8;
extern Unk_0228204c data_ov020_0228204c;
extern void func_ov020_022658b8(void *arg0);
extern void func_ov020_0226578c(void *arg0, int arg1);

void func_ov020_02265858(void *arg0) {
    data_02096fa8.unk4_3 = data_02096fa8.unk4_3 == 0;
    func_ov020_022658b8(arg0);
    func_ov020_0226578c(arg0, data_ov020_0228204c.unk9B8);
}
