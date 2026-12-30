#include "../game/sound_entry.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern SoundEntry data_021aa144[16];
extern void func_0202e1a8(SoundEntry *p, int a);

int func_0202dc14(u32 id) {
    int i;
    SoundEntry *best;
    int limit;
    int priority;
    SoundEntry *entry;
    SoundEntry *other;
    int order;
    u32 entryId;
    Unk021ab734 *def;

    if (((id >> 20) & 0xf) != 3) {
        return 0;
    }
    priority = data_021a9e84[id & 0xffff].unk0 & 0x7f;
    other = 0;
    best = 0;
    entry = data_021aa144;
    limit = 0x8000;
    for (i = 0; i < 16; i++, entry++) {
        if (entry->unk4e < 0) {
            continue;
        }
        entryId = entry->id;
        def = &data_021a9e84[entryId & 0xffff];
        order = entry->unk53;
        if (order < 0 || order >= limit) {
            continue;
        }
        if (((entryId >> 20) & 0xf) != 3) {
            continue;
        }
        if ((def->unk0 & 0x7f) > priority) {
            continue;
        }
        if (entry->unk0->unk5a == 1) {
            limit = order;
            best = entry;
        } else {
            other = entry;
        }
    }
    if (best == 0) {
        if (other == 0) {
            return 0;
        }
        id = other->id;
        entry = data_021aa144;
        for (i = 0; i < 16; i++, entry++) {
            if (entry->unk4e >= 0 && entry->id == id) {
                func_0202e1a8(entry, 0);
            }
        }
        return 1;
    }
    func_0202e1a8(best, 0);
    return 1;
}
