#include "game/deck_cards.h"
#include <nitro/mi.h>
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[8];
    u16 count;
    u16 data[1];
} DeckFile;

extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);

/* Each of the three lists starts with its own count. */
int func_02012b20(DeckCards *deck, const char *path) {
    DeckFile *file = func_02006d98(path, 4);
    u16 *next;
    u32 i;

    MI_CpuClear16(deck, sizeof(*deck));
    deck->count = file->count;
    next = file->data;
    for (i = 0; i < deck->count; i++) {
        deck->cards[i] = *next++;
    }
    deck->fusionCount = *next++;
    for (i = 0; i < deck->fusionCount; i++) {
        deck->fusion[i] = *next++;
    }
    deck->sideCount = *next++;
    for (i = 0; i < deck->sideCount; i++) {
        deck->side[i] = *next++;
    }
    func_02006d70(file);
    return 1;
}
