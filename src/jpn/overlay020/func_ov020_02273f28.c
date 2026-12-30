#include "../game/ov020_shared.h"

Ov020_0227654c *func_ov020_02273f28(int id) {
    Ov020_0227654c *entry;

    for (entry = data_0206a2d0; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
