#include "../game/ov020_effect.h"
#include "../game/ov020_start_effect.h"

int Ov020_StartSpiritReturnOrEffect(Ov020Effect *self, Ov020Effect *arg) {
    if (self->category == 1 && self->event == 5) {
        return 1;
    }
    switch (self->id) {
    case 0x1503:
        return Ov020_StartOptionalActivation(self, arg);
    }
    return 1;
}
