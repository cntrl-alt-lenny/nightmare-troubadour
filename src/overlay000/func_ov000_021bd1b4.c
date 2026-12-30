typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    u32 unk4;
    u8 pad8[0xa4];
    u16 unkAC[1];
} Unk_021bd1b4;

/* Empty list: its definition names one parameter, but a second argument is passed here. */
extern int func_ov000_021bc7e0(int id, int card);
extern int func_ov000_021bbe7c(int arg0, int arg1, int arg2);

void func_ov000_021bd1b4(Unk_021bd1b4 *arg0) {
    u32 i;

    for (i = 0; i < arg0->unk4; i++) {
        u16 id = arg0->unkAC[i];

        if (func_ov000_021bc7e0(0, id) != 0) {
            func_ov000_021bbe7c(0, id, 4);
        }
    }
}
