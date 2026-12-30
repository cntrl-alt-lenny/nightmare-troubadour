extern char data_ov003_021ba710[];
typedef struct {
    char pad0[0x94];
} Unk_021bb224;

extern Unk_021bb224 data_ov003_021bb224;
extern int func_ov003_021b6f30(void *handle);
extern int func_ov003_021b7a10(void *, int);
extern int func_ov003_021b7e18(void *);
extern int func_0201f2cc(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov003_021b64a4(void) {
    func_ov003_021b6f30(data_ov003_021ba710);
    func_ov003_021b7a10(&data_ov003_021bb224, 0);
    func_ov003_021b7e18(&data_ov003_021bb224);
    func_0201f2cc();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    return 1;
}
