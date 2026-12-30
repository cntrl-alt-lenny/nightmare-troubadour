#include "../game/graphics_file.h"
#include "../game/script_state.h"

extern const char data_02068d44[];
extern const char data_02068d50[];
extern const char data_02068d5c[];

extern int func_02006bbc(const char *text, const char *pattern);
extern void *func_02026f30(int id);
extern void *func_02026e80(int id);
extern void *func_02006cbc(const char *path, int mode);
extern void *func_02026fe0(int id);
extern int func_0201a658(GraphicsFile *file, int texture, int palette);
extern void func_02006c94(void *arg0);

/* Mode 1 stops after reading. Mode 2 only processes data already in memory. */
int func_0201f2fc(int mode) {
    ScriptShared *shared = &gScriptShared;
    ScriptLoadRequest *entry;

    if (data_0218f034.unk16 == data_0218f034.unk14) {
        return 0;
    }
    entry = &shared->loads[shared->unk3116];
    if (entry->data == 0) {
        if (mode == 2) {
            return 0;
        }
        switch (entry->type) {
        case LOAD_TEXTURE:
            if (func_02006bbc(entry->name, data_02068d44) >= 0) {
                entry->data = func_02026f30((entry->name[8] - '0') * 1000 +
                    (entry->name[9] - '0') * 100 + (entry->name[10] - '0') * 10 +
                    (entry->name[11] - '0'));
            } else if (func_02006bbc(entry->name, data_02068d50) >= 0) {
                entry->data = func_02026e80((entry->name[9] - '0') * 1000 +
                    (entry->name[10] - '0') * 100 + (entry->name[11] - '0') * 10 +
                    (entry->name[12] - '0'));
            } else {
                entry->data = func_02006cbc(entry->name, 4);
            }
            break;
        case LOAD_BACKGROUND:
            entry->data = func_02006cbc(entry->name, 4);
            entry->out->file = entry->data;
            break;
        case LOAD_SPRITE:
            if (func_02006bbc(entry->name, data_02068d5c) >= 0) {
                entry->data = func_02026fe0((entry->name[8] - '0') * 1000 +
                    (entry->name[9] - '0') * 100 + (entry->name[10] - '0') * 10 +
                    (entry->name[11] - '0'));
            } else {
                entry->data = func_02006cbc(entry->name, 4);
            }
            entry->out->file = entry->data;
            break;
        }
        if (mode == 1) {
            return 1;
        }
    }
    switch (entry->type) {
    case LOAD_TEXTURE:
        func_0201a658(entry->data, entry->texture, entry->palette);
        break;
    case LOAD_BACKGROUND:
    case LOAD_SPRITE:
        GraphicsLoad_Run(entry->out);
        break;
    }
    func_02006c94(entry->data);
    entry->data = 0;
    if (entry->callback != 0) {
        entry->callback(entry->arg);
    }
    shared->unk3116++;
    if (shared->unk3116 >= SCRIPT_LOADS) {
        shared->unk3116 = 0;
    }
    return 1;
}
