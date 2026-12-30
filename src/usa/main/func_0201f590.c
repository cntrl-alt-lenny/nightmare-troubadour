#include "../game/script_state.h"

extern void func_02006c94(void *arg0);

int func_0201f590(ScriptLoadRequest *request) {
    ScriptShared *shared = &gScriptShared;
    int i, found;

    if (!request->name[0]) {
        return 0;
    }
    if (shared->unk3116 != shared->unk3114) {
        i = shared->unk3116;
        found = 0;
        while (i != shared->unk3114) {
            ScriptLoadRequest *entry = &shared->loads[i];

            switch (entry->type) {
            case 0:
                found = entry->type == request->type && entry->texture == request->texture &&
                    entry->palette == request->palette;
                break;
            case 1:
            case 2:
                found = entry->type == request->type &&
                    entry->out->layer == request->out->layer &&
                    entry->out->tileOffset == request->out->tileOffset &&
                    entry->out->paletteOffset == request->out->paletteOffset &&
                    entry->out->useExtendedPalette == request->out->useExtendedPalette;
                break;
            }
            if (found) {
                if (entry->data) {
                    func_02006c94(entry->data);
                }
                *entry = *request;
                return 1;
            }
            i++;
            if (i >= SCRIPT_LOADS) {
                i = 0;
            }
        }
    }
    if (shared->unk3114 == shared->unk3116 - 1 ||
        (shared->unk3114 == SCRIPT_LOADS - 1 && shared->unk3116 == 0)) {
        return 0;
    }
    shared->loads[shared->unk3114] = *request;
    shared->unk3114++;
    if (shared->unk3114 >= SCRIPT_LOADS) {
        shared->unk3114 = 0;
    }
    return 1;
}
