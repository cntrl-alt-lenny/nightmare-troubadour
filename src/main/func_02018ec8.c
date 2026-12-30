typedef struct {
    unsigned char pad0[0x12];
    unsigned short unk12;
    unsigned char pad14[8];
} UnkStruct_0206130c;

extern UnkStruct_0206130c data_0206130c[];
extern void *func_02019a88(void);
extern int func_02018fb8(int id);
extern int func_020190ac(int id);
extern void func_0201906c(int id, int value);
extern void func_02018fdc(int id, int amount);
extern void func_02018f88(int id, int value);

int func_02018ec8(int id, int amount) {
    UnkStruct_0206130c *info;
    int value;
    int limit;

    func_02019a88();
    value = func_02018fb8(id);
    info = &data_0206130c[id - 1];
    limit = info->unk12;
    if (func_020190ac(id) != 0) {
        amount >>= 1;
    }
    if (value < limit) {
        value += amount;
        if (value < 0) {
            value = 0;
        }
        if (value >= limit) {
            func_02018fdc(id, -(value - limit + limit * 2));
            value = limit;
            if (func_020190ac(id) != 0) {
                func_0201906c(id, 0);
            }
        }
    } else {
        func_02018fdc(id, -amount);
    }
    func_02018f88(id, value);
    return 1;
}
