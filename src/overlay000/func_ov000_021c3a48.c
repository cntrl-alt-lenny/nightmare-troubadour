typedef unsigned int u32;

typedef struct Entry Entry;
typedef int (*EntryFunc)(Entry *entry);

struct Entry {
    EntryFunc unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
};

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 8;
    u32 unk0_9 : 23;
} Flags;

extern Flags data_ov000_0225d1ec;
extern Entry *func_ov000_021c3e48(void);
extern int func_ov000_021c3bd0(int *args, int arg1, int arg2, int arg3);
extern void func_ov000_021c3e64(int count);

int func_ov000_021c3a48(Entry *args) {
    int result;
    int left;
    int op;
    int right;
    EntryFunc func;

    op = args[0].unk8;
    data_ov000_0225d1ec.unk0_1++;
    /* A type with a high byte is the address of a function that gives the value. */
    func = args[1].unk0;
    left = ((u32)func & 0xff000000) ? func(&args[1]) : args[1].unk4;
    func = args[2].unk0;
    right = ((u32)func & 0xff000000) ? func(&args[2]) : args[2].unk4;

    switch (op) {
    case '==':
        result = left == right;
        break;
    case '!=':
        result = left != right;
        break;
    case '>':
        result = left > right;
        break;
    case '<':
        result = left < right;
        break;
    case '>=':
        result = left >= right;
        break;
    case '<=':
        result = left <= right;
        break;
    }
    func_ov000_021c3e64(2);
    if (!result) {
        func_ov000_021c3e64(func_ov000_021c3bd0((int *)func_ov000_021c3e48(), 3, 4, 0));
    }
    return 1;
}
