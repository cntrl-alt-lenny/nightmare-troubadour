typedef struct {
    int unk0;
    int unk4[2];
    void **unkC;
    int unk10[2];
    int unk18;
    int unk1c;
} Unk_021c7770;

typedef struct {
    char *unk0;
    int *unk4;
    int *unk8;
    int *unkC;
    int *unk10;
    int unk14;
    int *unk18;
    char pad1c[0xc];
} Unk_021b8e24;

extern const char data_ov000_0225a628[];

extern void func_02037148(void *obj, void *value);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void func_ov000_021b9c68(Unk_021b8e24 *arg0);
extern int func_ov000_021b8e24(Unk_021b8e24 *arg0);

void func_ov000_021c7770(Unk_021c7770 *arg0, const char *name) {
    int zero;
    char text[0x20];
    Unk_021b8e24 params;

    func_02037148(&arg0->unk1c, *arg0->unkC);
    zero = 0;
    OS_SPrintf(text, data_ov000_0225a628, name);
    func_ov000_021b9c68(&params);
    params.unk0 = text;
    params.unk4 = arg0->unk4;
    params.unk8 = &arg0->unk18;
    params.unkC = arg0->unk10;
    params.unk10 = &arg0->unk1c;
    params.unk18 = &zero;
    func_ov000_021b8e24(&params);
}
