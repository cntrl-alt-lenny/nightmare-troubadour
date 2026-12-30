typedef unsigned int u32;

typedef struct {
    char pad0[0xc];
    int unkC;
    char pad10[0x14];
    int unk24;
    char pad28[0x1c];
    int unk44;
    int unk48;
} UnkStruct;

#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)

extern int func_ov006_021bc970(UnkStruct *self, int show);
extern int func_ov006_021bc8c0(UnkStruct *self);
extern int func_ov006_021bc7d0(UnkStruct *self);
extern int func_ov006_021bc138(UnkStruct *self);
extern int func_ov006_021bba3c(UnkStruct *self);
extern int func_ov006_021bb9bc(UnkStruct *self);

int func_ov006_021be1b0(UnkStruct *self) {
    if (self->unkC == 0x3c) {
        func_ov006_021bc970(self, 1);
        func_ov006_021bc8c0(self);
        func_ov006_021bc7d0(self);
        self->unk44 = 1;
        if (self->unk24 == 0) {
            func_ov006_021bc138(self);
        } else {
            func_ov006_021bba3c(self);
        }
        func_ov006_021bb9bc(self);
        self->unk44 = 0;
    } else if (self->unkC > 0x3c) {
        int x;

        if (self->unkC < 0x3c) {
            x = -0x100;
        } else {
            x = -((0x5a - self->unkC) * 0x100) / 30;
        }
        REG_DB_BG3OFS = (x & 0x1ff) | 0x1e80000;
    }
    return 1;
}
