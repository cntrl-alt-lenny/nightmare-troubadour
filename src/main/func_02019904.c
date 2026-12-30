typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 1;
    u32 unk0_2 : 6;
    u32 unk0_8 : 24;
} UnkFlags_02019a88;

typedef struct {
    u8 pad0[0x3dc];
    UnkFlags_02019a88 unk3DC[44];
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02019904(int a, int b) {
    func_02019a88()->unk3DC[a - 1].unk0_1 = b;
}
