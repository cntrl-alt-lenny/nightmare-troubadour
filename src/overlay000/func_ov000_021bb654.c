typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xd0];
    u32 unkD0 : 8;
    u32 unkD1 : 8;
    u32 unkD2_0 : 1;
    u32 unkD2_1 : 1;
    u32 unkD2_2 : 1;
    u32 unkD2_3 : 1;
} UnkStruct;

extern void func_ov000_021ba354(UnkStruct *self, int x, int y);

void func_ov000_021bb654(UnkStruct *self, int x, int y) {
    func_ov000_021ba354(self, x, y);
    self->unkD1 = 0;
}
