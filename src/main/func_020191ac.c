typedef unsigned char u8;

typedef struct {
    u8 pad0[0x4b0];
    int unk4B0;
} UnkStruct_02019a88;

extern u8 data_02060d20[][16];
extern UnkStruct_02019a88 *func_02019a88(void);

int func_020191ac(int a) {
    return data_02060d20[a - 1][func_02019a88()->unk4B0];
}
