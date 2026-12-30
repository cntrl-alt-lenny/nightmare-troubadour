#include "game/sound_entry.h"
typedef unsigned short u16;
typedef unsigned int u32;

void func_0202dcc4(SoundEntry *p, int clear) {
    SoundEntry *entry;
    int i;
    int count;
    int old;
    int end;
    u32 id;
    int j;
    int old2;
    int count2;
    SoundEntry *entry2;

    if (p == 0) return;
    if (p->unk4e >= 2) {
        if (p->unk4e >= 18) {
            i = 18;
            end = 26;
        } else {
            i = 2;
            end = 18;
        }
    } else {
        i = 0;
        end = 2;
    }
    entry = &data_021ab8f4[i];
    old = p->unk53;
    count = 0;
    if (old < 0) old = 0xff;
    do {
        if (entry->unk4e >= 0) {
            count++;
            if (entry->unk53 >= old) --entry->unk53;
        }
        i++;
        entry++;
    } while (i < end);
    p->unk53 = count;
    old2 = p->unk52;
    id = p->id;
    entry2 = data_021ab8f4;
    if (old2 < 0) old2 = 0xff;
    j = count2 = 0;
    for (; j < 26; j++, entry2++) {
        if (entry2->unk4e >= 0 && entry2->id == id) {
            count2++;
            if (entry2->unk52 >= old2) --entry2->unk52;
        }
    }
    p->unk52 = count2;
    if (clear) {
        p->unk53 = -1;
        p->unk52 = p->unk53;
    }
}
