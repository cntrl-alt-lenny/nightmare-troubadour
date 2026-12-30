typedef unsigned short u16;

typedef struct {
    char pad0[0xe];
    u16 unke;
    char pad10[6];
    u16 unk16;
    u16 unk18;
    char pad1a[2];
} UnkStruct_0206130c;

typedef struct UnkStruct_02019a88 UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_02019048(int id);
extern void func_02018fdc(int a, int b);

extern UnkStruct_0206130c data_0206130c[];

void func_02018780(int index) {
    UnkStruct_0206130c *entry;
    int value;

    func_02019a88();
    value = func_02019048(index);
    entry = &data_0206130c[index - 1];
    func_02018fdc(index, entry->unke + value);
}
