typedef struct {
    char pad0[0x90];
    void *unk90;
    void *unk94;
} Unk_021c7b80;

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} Unk_ov021_0225f894;

extern Unk_021c7b80 data_ov022_0226a8ec;
extern Unk_ov021_0225f894 data_ov022_0226aa2c;
extern void func_ov022_0225f554(Unk_021c7b80 *arg0);
extern void func_ov022_0225f320(Unk_ov021_0225f894 *arg0);

int func_ov022_0225e630(void) {
    func_ov022_0225f554(&data_ov022_0226a8ec);
    func_ov022_0225f320(&data_ov022_0226aa2c);
    return 1;
}
