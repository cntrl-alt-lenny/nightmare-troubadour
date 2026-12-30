#include "game/memory_clear.h"
#include "game/ov006_shared.h"

extern int func_ov006_021bd00c(Ov006_021bb7dc *self);
extern int func_ov006_021bcc84(Ov006_021bb7dc *self);
extern void *func_0202d7fc(int a, int b, int c, int d);

int func_ov006_021be710(Ov006_021bb7dc *self) {
    MI_CpuClear32(&data_ov006_021c0370, sizeof(data_ov006_021c0370));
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
