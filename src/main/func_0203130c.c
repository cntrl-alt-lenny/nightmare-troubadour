typedef struct {
    char pad0[0xc];
    int unkc;
    int unk10;
} Block;

extern int *data_021ac2ac;
extern Block **data_021ac2a8;
extern short data_02093678;
extern int *data_021ac2a4;

void func_0203130c(Block *block) {
    if (data_021ac2ac == 0) {
        return;
    }
    *data_021ac2ac = block->unk10;
    data_021ac2ac[1] = 0xffff;
    data_021ac2ac += 1;

    *data_021ac2a8 = block;
    data_021ac2a8[1] = 0;
    data_021ac2a8 += 1;

    data_02093678++;
    *data_021ac2a4 += block->unkc;
}
