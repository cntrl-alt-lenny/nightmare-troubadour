typedef struct {
    char pad0[0x298];
    short unk298;
    short unk29a;
    unsigned int unk29c_0 : 4;
    unsigned int unk29c_4 : 28;
} Entry;

typedef struct {
    Entry unk0[40];
    char pad6900[0xe8];
    unsigned int unk69e8_0 : 9;
    unsigned int unk69e8_9 : 4;
    unsigned int unk69e8_13 : 19;
} Ov011_0227269c;

typedef struct {
    char pad0[0xc9f0];
    unsigned int unkc9f0_0 : 8;
    unsigned int unkc9f0_8 : 4;
    unsigned int unkc9f0_12 : 20;
} Ov011_0226d06c;

extern Ov011_0227269c data_ov011_0227269c;
extern Ov011_0226d06c data_ov011_0226d06c;
extern void func_ov011_02262750(Entry *entry, int count);
extern void func_ov011_02262328(Entry *entry, int count);
extern void func_ov011_0226251c(Ov011_0227269c *list, int count);

void func_ov011_02261e0c(void)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Ov011_0227269c *list = &data_ov011_0227269c;
    int i;

    for (i = 0; i < 40; i++) {
        func_ov011_02262750(&list->unk0[i], 10);
        func_ov011_02262328(&list->unk0[i], 10);
        list->unk0[i].unk298 = 0;
        list->unk0[i].unk29a = 0;
        list->unk0[i].unk29c_0 = 0;
    }
    func_ov011_0226251c(list, 10);
    list->unk69e8_9 = 15;
    work->unkc9f0_8 = 0;
}
