#include "game/memory_clear.h"

typedef struct {
    char pad0[4];
    int unk4;
    char pad8[4];
    int unkC;
    char pad10[0x40];
    int unk50;
} UnkStruct;

extern char data_ov006_021c0370[];

extern int func_ov006_021bd00c(UnkStruct *self);
extern int func_ov006_021bcc84(UnkStruct *self);
extern void *func_0202d7fc(int a, int b, int c, int d);

int func_ov006_021be710(UnkStruct *self) {
    MI_CpuClear32(data_ov006_021c0370, 0x78);
    self->unk4 = 0;
    self->unkC = 0;
    self->unk50 = 0;
    func_ov006_021bd00c(self);
    func_ov006_021bcc84(self);
    self->unk50 = 1;
    func_ov006_021bd00c(self);
    func_ov006_021bcc84(self);
    func_0202d7fc(1, 1, 0, -1);
    return 1;
}
