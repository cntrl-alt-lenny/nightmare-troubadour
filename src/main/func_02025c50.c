#include "game/memory_clear.h"

typedef struct {
    int id;
    unsigned char data[0x1c8];
} Entry;

extern Entry data_0219c534[128];

Entry *func_02025c50(int id) {
    Entry *table = data_0219c534;
    int i;
    Entry *entry;
    Entry *cursor = table;
    i = 0;
    do {
        if (!cursor->id) {
            break;
        }
        cursor++;
        i++;
    } while (i < 128);
    if (i == 128) {
        return 0;
    }
    entry = &table[i];
    MI_CpuClear32(entry, sizeof(*entry));
    entry->id = id;
    return entry;
}
