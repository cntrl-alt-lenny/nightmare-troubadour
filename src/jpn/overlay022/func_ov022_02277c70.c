#include "../game/ov022_shared.h"

int func_ov022_02277c70(void) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;

    if (scene->unk1f8 != 0 && scene->unk200 == 3) {
        return 1;
    }
    return 0;
}
