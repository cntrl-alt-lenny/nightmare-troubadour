typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x2c8];
    u32 unk2c8_0 : 8;
    u32 unk2c8_8 : 1;
    u32 unk2c8_9 : 16;
    u32 unk2c8_25 : 7;
    u16 unk2cc;
} Struct_ov018_022602c0;

extern Struct_ov018_022602c0 data_ov018_022602c0;
extern void func_ov018_0225fef8(u32 id);

void func_ov018_0225feb4(u32 id)
{
    data_ov018_022602c0.unk2c8_9 = id;
    func_ov018_0225fef8(id);
}
