typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x9ec];
    u32 unk9ec_0 : 16;
    u32 unk9ec_16 : 4;
    u32 unk9ec_20 : 12;
} Ov011_0227906c;

typedef struct {
    char pad0[0xc2];
    u16 unkc2;
} Ov011_0227926c;

typedef struct {
    char pad0[0xc9ea];
    short unkc9ea;
    short unkc9ec;
    char padc9ee[6];
    u32 unkc9f4_0 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 13;
} Ov011_0226d06c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0227926c data_ov011_0227926c;
extern Ov011_0226d06c data_ov011_0226d06c;
extern int func_ov000_021bc994(int id);
extern int func_ov000_021bb808(int id);

void func_ov011_02264cec(void)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int count = data_ov011_0227926c.unkc2;
    int total;

    switch (data_ov011_0227906c.unk9ec_16) {
    case 0:
    case 1:
        func_ov000_021bc994(work->unkc9f4_16 - 1);
        if (work->unkc9ea == -1 || work->unkc9ea > count - 1) {
            work->unkc9ea = count - 1;
        }
        return;
    case 2:
    case 3:
        total = func_ov000_021bb808(work->unkc9f4_16 - 1);
        if (total == 0) {
            work->unkc9ea = -1;
            work->unkc9ec = 0;
            return;
        }
        if (work->unkc9ea == -1 || work->unkc9ec + work->unkc9ea * 8 >= total) {
            work->unkc9ea = (total - 1) / 8;
            work->unkc9ec = (total - 1) % 8;
        }
        return;
    }
}
