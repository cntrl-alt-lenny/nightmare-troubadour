#include "game/ov000_shared.h"

typedef struct Entry Entry;
typedef int (*Handler)(Entry *entry);

struct Entry {
    union {
        int index;
        Handler handler;
    } unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
};

typedef struct {
    Handler unk0[13];
} HandlerTable;

extern const HandlerTable data_ov000_022582a8;

/* The first word of an entry is either an index into the table or the handler itself. */
Handler func_ov000_021c36e8(Ov000_021c36e8 *record) {
    Entry *entry = (Entry *)record;
    HandlerTable table = data_ov000_022582a8;

    if (entry->unk0.index & 0xff000000) {
        return entry->unk0.handler;
    }
    return table.unk0[entry->unk0.index];
}
