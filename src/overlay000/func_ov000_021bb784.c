typedef struct {
    unsigned short unk0;
    unsigned short unk2;
} Unk_021bb7a0;

extern Unk_021bb7a0 *func_ov000_021bb7a0(int arg0);

unsigned short func_ov000_021bb784(int arg0, int index) {
    return func_ov000_021bb7a0(arg0)[index].unk0;
}
