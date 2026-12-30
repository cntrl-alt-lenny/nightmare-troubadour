typedef struct {
    int unk0;
    char pad4[0xc];
    unsigned char unk10;
} UnkStruct_020133b8;

extern unsigned int func_020189e0(void);
extern int func_02018640(int arg0);
extern int func_ov000_021c402c(int row, int column);
extern int func_0201379c(int arg0, int arg1);

void func_020133b8(UnkStruct_020133b8 *arg0) {
    int row = arg0->unk10;
    int kind = func_020189e0();

    if (kind == 2) {
        arg0->unk0 = func_ov000_021c402c(row, func_02018640(row) <= 3 ? 0x17 : 0x18);
    } else {
        arg0->unk0 = func_0201379c(row, kind + 1);
    }
}
