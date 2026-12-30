typedef unsigned short u16;

typedef struct {
    char pad0[0x16];
    u16 unk16;
    u16 unk18;
    char pad1a[2];
} UnkStruct_0206130c;

typedef struct UnkStruct_02019a88 UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_02018ec8(int index, int value);

extern UnkStruct_0206130c data_0206130c[];

int func_020187c4(int index) {
    UnkStruct_0206130c *entry;

    func_02019a88();
    entry = &data_0206130c[index - 1];
    return func_02018ec8(index, entry->unk16);
}
