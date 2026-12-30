#include "game/sound_entry.h"
typedef unsigned short u16;
typedef unsigned int u32;

extern u16 data_021ab708;
extern SoundEntry *func_0202d3b4(u32 id);
extern int func_0202ce40(SoundEntry *entry, int mode, int arg2, int arg3, int arg4);

int func_0202cbe8(u32 id, int mode, int arg2, int arg3, int arg4) {
    SoundEntry *entry;
    int i;

    if (!(data_021ab708 & 0x4000)) {
        return 0;
    }
    if (arg2 < 0) {
        arg2 = 8;
    }
    if (arg3 < 0) {
        arg3 = 8;
    }
    if (arg4 < 0) {
        arg4 = 8;
    }
    entry = func_0202d3b4(id);
    if (entry == 0) {
        entry = data_021ab8f4;
        switch (id) {
        case 0x8f00000:
            for (i = 0; i < 26; i++, entry++) {
                if (entry->unk4e >= 0 && !(entry->id & 0x1000000) && data_021ab73c != entry) {
                    func_0202ce40(entry, mode, arg2, arg3, arg4);
                }
            }
            break;
        case 0x8f00001:
            for (i = 0; i < 26; i++, entry++) {
                if (entry->unk4e >= 0 && (entry->id & 0x3000000) == 0x1000000) {
                    func_0202ce40(entry, mode, arg2, arg3, arg4);
                }
            }
            break;
        case 0x8f00002:
            for (i = 0; i < 26; i++, entry++) {
                if (entry->unk4e >= 0 && (entry->id & 0x3000000) == 0x3000000) {
                    func_0202ce40(entry, mode, arg2, arg3, arg4);
                }
            }
            break;
        case 0x8f00003:
            for (i = 0; i < 26; i++, entry++) {
                if (entry->unk4e >= 0 && (entry->id & 0x1000000)) {
                    func_0202ce40(entry, mode, arg2, arg3, arg4);
                }
            }
            break;
        case 0x8f00004:
            for (i = 0; i < 26; i++, entry++) {
                if (entry->unk4e >= 0 && data_021ab73c != entry) {
                    func_0202ce40(entry, mode, arg2, arg3, arg4);
                }
            }
            break;
        default:
            return 0;
        }
        return 1;
    }
    return func_0202ce40(entry, mode, arg2, arg3, arg4);
}
