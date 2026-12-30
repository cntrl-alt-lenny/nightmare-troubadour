#include "../game/ov020_chain_state.h"
#include "../game/ov020_request.h"
#include "../game/ov020_start_effect.h"

typedef unsigned short u16;
int Ov020_StartAxeOfDespair(Ov020Effect *self, Ov020Effect *arg) {
    switch (gOv020_Chain.startState) {
    default: {
        int result = Ov020_StartOptionalActivation(self, arg);
        if (result != 1) return result;
        gOv020_Chain.startState = 10;
        return 0;
    }
    case 10:
        Ov020_RequestTributeChoice(self->player, 0xffff, 1);
        ++gOv020_Chain.startState;
        return 0;
    case 11:
        return 1;
    }
}
