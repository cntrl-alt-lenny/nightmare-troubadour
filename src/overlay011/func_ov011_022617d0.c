typedef struct {
    char pad0[0x9f4];
    unsigned int unk9f4_0 : 16;
    unsigned int unk9f4_16 : 3;
    unsigned int unk9f4_19 : 13;
} Ov011_0227906c;

typedef struct {
    char pad0[0xc9ea];
    short unkc9ea;
    unsigned int unkc9ec_0 : 16;
    unsigned int unkc9ec_16 : 4;
    unsigned int unkc9ec_20 : 12;
} Ov011_0226d06c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;
extern int func_ov000_021bcdf0(int id, int index);
extern int func_ov000_021bc994(int id);
extern unsigned short func_ov000_021bb784(int arg0, int index);
extern int func_ov000_021bb808(int id);
extern void func_ov011_0226658c(int id);

void func_ov011_022617d0(void)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int index = data_ov011_0227906c.unk9f4_16 - 1;
    int id;
    int count;

    if (data_ov011_0227906c.unk9f4_16 == 0) {
        return;
    }
    switch (work->unkc9ec_16) {
    case 0:
        id = func_ov000_021bcdf0(index, work->unkc9ea);
        count = func_ov000_021bc994(index);
        break;
    case 2:
        id = func_ov000_021bb784(index, (short)work->unkc9ec_0 + work->unkc9ea * 8);
        count = func_ov000_021bb808(index);
        break;
    default:
        return;
    }
    if (id != 0 && count != 0) {
        func_ov011_0226658c(id);
    } else {
        func_ov011_0226658c(0);
    }
}
