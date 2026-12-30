#include <nitro/mi.h>
#include "../game/oam_buffers.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct OamArea {
    u16 from;
    u16 to;
    u16 current;
} OamArea;

typedef struct OamManager {
    int index;
    OamArea sprites;
    OamArea matrices;
    u16 id;
    u16 pad12;
    int copyWholeRange;
} OamManager;

extern u16 data_021ab4ac;

static inline int all_free(u16 *table, u16 from, u16 to) {
    u16 *p = (u16 *)((char *)table + from * 2);
    u16 *end = (u16 *)((char *)table + to * 2);

    while (p <= end) {
        if (*p != 0xffff) {
            return 0;
        }
        p++;
    }
    return 1;
}

/* The search tests both endpoints, but the last one is left free here. */
static inline void reserve(u16 *table, u16 from, u16 to, u16 id) {
    MI_CpuFill16((void *)((u32)table + from * 2), id, (to - from) * 2);
}

static inline u16 *extra_table(int engine) {
    OamBuffers *bank = &gNNS_G2dOamManagerBuffers[engine];

    return bank->affineOwner;
}

static inline u16 new_id(void) {
    return data_021ab4ac++;
}

int func_02033cc8(OamManager *manager, u16 first, u16 count, u16 firstMatrix, u16 matrixCount, int engine) {
    OamBuffers *bank = &gNNS_G2dOamManagerBuffers[engine];
    u16 last;

    {
        u16 *table = bank->spriteOwner;

        last = first + (count - 1);
        if (all_free(table, first, last)) {
            manager->id = new_id();
            manager->sprites.from = first;
            manager->sprites.to = last;
            manager->sprites.current = first;
            reserve(table, first, last, manager->id);
        } else {
            return 0;
        }
    }
    {
        u16 *table = extra_table(engine);

        if (matrixCount == 0) {
            manager->matrices.from = 32;
            manager->matrices.to = 0;
            manager->matrices.current = manager->matrices.from;
        } else {
            last = firstMatrix + (matrixCount - 1);

            if (all_free(table, firstMatrix, last)) {
                manager->matrices.from = firstMatrix;
                manager->matrices.to = last;
                manager->matrices.current = firstMatrix;
                reserve(table, firstMatrix, last, manager->id);
            } else {
                return 0;
            }
        }
    }
    manager->copyWholeRange = 0;
    manager->index = engine;
    return 1;
}
