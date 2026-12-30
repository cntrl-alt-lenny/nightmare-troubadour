typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    u32 unk4;
    u8 pad8[0xa4];
    u16 unkAC[];
} Unk_021bd1b4;

extern int func_ov000_021ba634(int id, int card);
extern int func_ov000_021b9cd0(int arg0, int arg1, int arg2);

void func_ov000_021bb008(Unk_021bd1b4 *arg0) {
    u32 i;

    for (i = 0; i < arg0->unk4; i++) {
        u16 id = arg0->unkAC[i];

        if (func_ov000_021ba634(0, id) != 0) {
            func_ov000_021b9cd0(0, id, 4);
        }
    }
}
