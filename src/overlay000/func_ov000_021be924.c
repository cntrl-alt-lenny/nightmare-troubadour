typedef struct {
    int unk0;
    int unk4;
    int unk8;
} Entry;

extern Entry data_ov000_0225ced4[];

Entry *func_ov000_021be924(int index) {
    return &data_ov000_0225ced4[index];
}
