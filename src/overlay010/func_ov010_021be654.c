#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct {
    void *unk0;
    void *unk4;
    int unk8;
    int unkC;
    int unk10;
    char pad14[0x2c];
    int unk40;
    char pad44[8];
    int unk4C;
    int unk50[23];
    int unkAC[23];
    int unk108[23];
    int unk164[23];
} Struct_ov010_021bfc3c;

typedef struct {
    char pad0[0xc60];
    int unkC60;
} Struct_02096fa8;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
} UnkStruct_021b8df4;

extern char data_ov010_021bfc3c[];
extern Struct_02096fa8 data_02096fa8;
extern UnkStruct_021b8df4 data_ov003_021bb378;

extern int func_02027984(u32 pack, int *out, int capacity);
extern void *func_020274c8(const char *arg0);
extern u32 Card_GetId(int index);
extern int Card_IsToken(int id);
extern int func_ov003_021b8fb8(void *arg0);
extern int func_ov003_021b8df4(UnkStruct_021b8df4 *arg0, int arg1, int arg2, int arg3);

int func_ov010_021be654(Struct_ov010_021bfc3c *self) {
    int cards[60];
    int count;
    int specialTotal;
    int owned;
    int specialHave;
    int i;
    int j;
    int index;
    int id;
    int total;
    int have;

    MI_CpuClear32(data_ov010_021bfc3c, 0xbfc);
    self->unk8 = 0;
    self->unk10 = 0;
    self->unk4C = 0;
    for (i = 0; i < 22; i++) {
        if ((1 << i) & data_02096fa8.unkC60) {
            self->unk50[self->unk4C] = i + 1;
            count = func_02027984(self->unk50[self->unk4C], cards, 60);
            owned = 0;
            for (j = 0; j < count; j++) {
                if ((int)func_020274c8((const char *)cards[j])) {
                    owned++;
                }
            }
            self->unkAC[self->unk4C] = count == 0 ? 0 : owned * 1000 / count;
            self->unk108[self->unk4C] = owned;
            self->unk164[self->unk4C] = count;
            self->unk4C++;
        }
    }
    for (index = 0, total = 0, have = 0, specialTotal = 0, specialHave = 0; index < 0x433; index++) {
        id = Card_GetId(index + 1);
        if (!Card_IsToken(id)) {
            if (id == 0x17cc || id == 0x18aa || id == 0x18c5) {
                if ((int)func_020274c8((const char *)id)) {
                    specialHave++;
                }
                specialTotal++;
            } else {
                if ((int)func_020274c8((const char *)id)) {
                    have++;
                }
                total++;
            }
        }
    }
    self->unk50[self->unk4C] = -1;
    self->unkAC[self->unk4C] = total == 0 ? 0 : have * 1000 / total;
    self->unk108[self->unk4C] = have + specialHave;
    self->unk164[self->unk4C] = total + specialTotal;
    self->unk4C++;
    self->unk40 = self->unk4C > 6 ? 1 : 0;
    func_ov003_021b8fb8(&data_ov003_021bb378);
    func_ov003_021b8df4(&data_ov003_021bb378, 0xb2, 0xbb, 0xd4);
    return 1;
}
