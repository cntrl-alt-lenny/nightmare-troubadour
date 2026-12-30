#include "../game/ov007_shared.h"

int func_ov007_021b5044(Ov007_021b8ecc *self) {
    int i;
    int j;
    int again;

    for (i = 0; i < 5; i++) {
        do {
            again = 0;
            self->unk2C[i] = self->unk24[func_ov007_021b4f60(self) % self->unk28];
            for (j = 0; j < i; j++) {
                if (self->unk2C[j] == self->unk2C[i]) {
                    again = 1;
                    break;
                }
            }
        } while (again);
    }
    return 1;
}
