typedef unsigned int u32;

typedef struct {
    char pad0[0x9ec];
    u32 unk9ec_0 : 16;
    u32 unk9ec_16 : 4;
    u32 unk9ec_20 : 12;
} Ov011_0227906c;

typedef struct {
    char pad0[0xc9ea];
    short unkc9ea;
    short unkc9ec;
} Ov011_0226d06c;

extern char data_ov011_02279324[];
extern Ov011_0226d06c data_ov011_0226d06c;
extern Ov011_0227906c data_ov011_0227906c;
extern int func_ov000_021b6bc8(void *);
extern int func_ov000_021bc994(int id);
extern int func_ov000_021bb808(int id);
extern void func_ov000_021b6ccc(void *list, int b, int c, int d, int e, int f, int g, u32 h, int i);
extern void func_ov000_021b6bc0(void *list, int value);
extern void func_ov000_021b6bd0(void *list, int value);

void func_ov011_0226472c(int index, int value)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    void *list = data_ov011_02279324;
    int first = func_ov000_021b6bc8(list);
    int rows = 0;
    int count = 0;

    switch (data_ov011_0227906c.unk9ec_16) {
    case 0:
        count = func_ov000_021bc994(index - 1);
        rows = 4;
        break;
    case 2:
        count = (func_ov000_021bb808(index - 1) + 7) / 8;
        rows = 5;
        break;
    }
    func_ov000_021b6ccc(list, 0xf0, 0x10, 0x10, 0x90, 0xd, 0x18, count, rows);
    switch (value) {
    case 0:
        if (first > count - rows) {
            first = count - rows;
        }
        if (first < 0) {
            first = 0;
        }
        func_ov000_021b6bc0(list, first);
        break;
    case 1:
    case 2:
        func_ov000_021b6bc0(list, 0);
        work->unkc9ea = 0;
        if (count == 0) {
            work->unkc9ec = -1;
        } else {
            work->unkc9ec = 0;
        }
        break;
    }
    if (count <= rows) {
        func_ov000_021b6bd0(list, 0);
    }
}
