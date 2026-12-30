typedef unsigned short u16;

enum { LOAD_TEXTURE, LOAD_BACKGROUND, LOAD_SPRITE };

typedef struct {
    char pad0[0x14];
    short unk14;
    short unk16;
} ScriptQueue;

typedef struct {
    char pad0[0xc];
    u16 headerSize;
    u16 count;
} GraphicsFile;

typedef struct {
    GraphicsFile *file;
    char pad4[0xc];
    short paletteOffset;
} GraphicsLoadRequest;

typedef struct {
    int type;
    char name[0x20];
    int texture;
    int palette;
    GraphicsLoadRequest *out;
    void (*callback)(void *arg);
    void *arg;
    void *data;
} ScriptLoadRequest;

typedef struct {
    char pad0[0x1314];
    ScriptLoadRequest loads[0x80];
    short unk3114;
    short unk3116;
} ScriptShared;

extern ScriptQueue data_021908f4; /* lies inside gScriptShared, at 0x3100 */
extern ScriptShared gScriptShared;
extern const char data_02069984[];
extern const char data_02069990[];
extern const char data_0206999c[];

extern int String_Find(const char *text, const char *pattern);
extern void *func_020270d8(int id);
extern void *func_02027028(int id);
extern void *func_02006d98(const char *path, int mode);
extern void *Card_LoadSmallPicture(int id);
extern int func_0201a80c(GraphicsFile *file, int texture, int palette);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

/* Mode 1 stops after reading. Mode 2 only processes data already in memory. */
int func_0201f4a4(int mode) {
    ScriptShared *shared = &gScriptShared;
    ScriptLoadRequest *entry;

    if (data_021908f4.unk16 == data_021908f4.unk14) {
        return 0;
    }
    entry = &shared->loads[shared->unk3116];
    if (entry->data == 0) {
        if (mode == 2) {
            return 0;
        }
        switch (entry->type) {
        case LOAD_TEXTURE:
            if (String_Find(entry->name, data_02069984) >= 0) {
                entry->data = func_020270d8((entry->name[8] - '0') * 1000 +
                    (entry->name[9] - '0') * 100 + (entry->name[10] - '0') * 10 +
                    (entry->name[11] - '0'));
            } else if (String_Find(entry->name, data_02069990) >= 0) {
                entry->data = func_02027028((entry->name[9] - '0') * 1000 +
                    (entry->name[10] - '0') * 100 + (entry->name[11] - '0') * 10 +
                    (entry->name[12] - '0'));
            } else {
                entry->data = func_02006d98(entry->name, 4);
            }
            break;
        case LOAD_BACKGROUND:
            entry->data = func_02006d98(entry->name, 4);
            entry->out->file = entry->data;
            break;
        case LOAD_SPRITE:
            if (String_Find(entry->name, data_0206999c) >= 0) {
                entry->data = Card_LoadSmallPicture((entry->name[8] - '0') * 1000 +
                    (entry->name[9] - '0') * 100 + (entry->name[10] - '0') * 10 +
                    (entry->name[11] - '0'));
            } else {
                entry->data = func_02006d98(entry->name, 4);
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
        func_0201a80c(entry->data, entry->texture, entry->palette);
        break;
    case LOAD_BACKGROUND:
    case LOAD_SPRITE:
        GraphicsLoad_Run(entry->out);
        break;
    }
    func_02006d70(entry->data);
    entry->data = 0;
    if (entry->callback != 0) {
        entry->callback(entry->arg);
    }
    shared->unk3116++;
    if (shared->unk3116 >= 0x80) {
        shared->unk3116 = 0;
    }
    return 1;
}
