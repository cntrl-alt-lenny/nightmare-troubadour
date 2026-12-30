typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEntry {
    char pad0[0x34];
    u32 unk34;
    char pad38[0x14];
    u16 unk4c;
    signed char unk4e;
    char pad4f[2];
    signed char unk51;
    signed char unk52;
    signed char unk53;
    char pad54[4];
} SoundEntry;

extern SoundEntry data_021ab8f4[26];

int func_0202ddd8(u32 id, int slot, u32 limit, int isEffect) {
    SoundEntry *entry, *best;
    int i;
    int start;
    int end;
    u32 count;
    int result;

    if (((id >> 20) & 0xf) != 4) {
        if (!isEffect) {
            i = 0;
            end = 2;
        } else {
            i = 2;
            end = 18;
        }
    } else {
        if (slot >= 0) slot &= 7;
        i = 18;
        end = 26;
    }
    entry = &data_021ab8f4[i];
    best = 0;
    start = i;
    count = 0;
    result = -1;
    if (slot >= 0) {
        if (limit == 1) return i + slot;
        for (; i < end; i++, entry++) {
            if (entry->unk4e >= 0) {
                if (entry->unk51 != slot) continue;
                if (entry->unk4c & 0x11) continue;
                count++;
                if (entry->unk34 != id) continue;
                if (!best || entry->unk52 < best->unk52) best = entry;
            } else {
                result = i;
            }
        }
    } else {
        for (; i < end; i++, entry++) {
            if (entry->unk4e >= 0) {
                if (entry->unk34 != id) continue;
                if (entry->unk51 != slot) continue;
                if (entry->unk4c & 0x11) continue;
                count++;
                if (!best || entry->unk52 < best->unk52) best = entry;
            } else {
                result = i;
            }
        }
    }
    if (count >= limit || (result < 0 && best)) result = best->unk4e;
    if (result < 0) {
        int oldest = 255;
        entry = &data_021ab8f4[start];
        for (; start < end; start++, entry++) {
            if (entry->unk4e >= 0 && entry->unk53 < oldest && (entry->unk34 & 0x1000000)) {
                oldest = entry->unk53;
                result = start;
            }
        }
    }
    return result;
}
