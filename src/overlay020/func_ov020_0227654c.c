#include "game/ov020_shared.h"

extern Ov020_0227654c data_0206af70[];

Ov020_0227654c *func_ov020_0227654c(int id) {
    Ov020_0227654c *entry;

    for (entry = data_0206af70; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
