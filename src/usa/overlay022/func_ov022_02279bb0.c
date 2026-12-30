#include "../game/ov022_shared.h"

int func_ov022_02279bb0(void) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    int choice;

    if (scene->unk1f8 == 0) {
        return 0;
    }
    choice = scene->unk1fc;
    switch (choice) {
    case 0:
    case 1:
    case 2:
        return (choice == scene->unk200) ? 1 : 0;
    case 3:
        return (scene->unk200 == 4) ? 1 : 0;
    case 4:
        return (scene->unk200 == 3) ? 1 : 0;
    }
    return 0;
}
