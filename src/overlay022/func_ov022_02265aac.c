typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} Unk_ov021_0225f894;

extern Unk_ov021_0225f894 data_ov022_0226aa2c;
extern Unk_ov021_0225f894 data_ov022_0226aa90;
extern int func_02020990(void);
extern void func_ov022_0225f320(Unk_ov021_0225f894 *arg0);

int func_ov022_02265aac(void) {
    func_02020990();
    func_ov022_0225f320(&data_ov022_0226aa2c);
    func_ov022_0225f320(&data_ov022_0226aa90);
    return 1;
}
