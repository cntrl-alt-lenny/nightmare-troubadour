#include "../game/ov000_shared.h"

typedef int (*Handler)(Ov000_021c36e8 *entry);

typedef struct {
    union {
        int index;
        Handler handler;
    } unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Entry;

typedef struct {
    Handler unk0[13];
} HandlerTable;

extern const HandlerTable data_ov000_02254e68;

/* The first word of an entry is either an index into the table or the handler itself. */
Handler func_ov000_021c15d4(Ov000_021c36e8 *record) {
    Entry *entry = (Entry *)record;
    HandlerTable table = data_ov000_02254e68;

    if (entry->unk0.index & 0xff000000) {
        return entry->unk0.handler;
    }
    return table.unk0[entry->unk0.index];
}
