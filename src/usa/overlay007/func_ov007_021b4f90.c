#include "../game/ov007_shared.h"

int func_ov007_021b4f90(Ov007_021b8ecc *self) {
    int i;
    int j;
    int again;
    int count;

    for (i = 0; i < 10; i++) {
        do {
            again = 0;
            self->unk40[i] = func_ov007_021b4f60(self) % 5;
            count = 0;
            for (j = 0; j < i; j++) {
                if (self->unk40[j] == self->unk40[i]) {
                    count++;
                }
            }
            if (count >= 2) {
                again = 1;
            }
        } while (again);
    }
    return 1;
}
