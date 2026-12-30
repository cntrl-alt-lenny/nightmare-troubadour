typedef unsigned short u16;

typedef struct {
    char pad0[0xc];
    int unkC;
    short unk10;
    char pad12[2];
    u16 unk14_0 : 4;
    u16 unk14_4 : 1;
} ScriptLoadOut;

typedef struct {
    int type;
    char name[0x20];
    int unk24;
    int unk28;
    ScriptLoadOut *out;
    int unk30;
    int unk34;
    void *data;
} ScriptLoadRequest;

typedef struct {
    char pad0[0x1314];
    ScriptLoadRequest loads[0x80];
    short unk3114;
    short unk3116;
} ScriptShared;

extern ScriptShared gScriptShared;

extern void func_02006d70(void *arg0);

int func_0201f738(ScriptLoadRequest *request) {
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
                found = entry->type == request->type && entry->unk24 == request->unk24 &&
                    entry->unk28 == request->unk28;
                break;
            case 1:
            case 2:
                found = entry->type == request->type &&
                    entry->out->unk14_0 == request->out->unk14_0 &&
                    entry->out->unkC == request->out->unkC &&
                    entry->out->unk10 == request->out->unk10 &&
                    entry->out->unk14_4 == request->out->unk14_4;
                break;
            }
            if (found) {
                if (entry->data) {
                    func_02006d70(entry->data);
                }
                *entry = *request;
                return 1;
            }
            i++;
            if (i >= 0x80) {
                i = 0;
            }
        }
    }
    if (shared->unk3114 == shared->unk3116 - 1 ||
        (shared->unk3114 == 0x7f && shared->unk3116 == 0)) {
        return 0;
    }
    shared->loads[shared->unk3114] = *request;
    shared->unk3114++;
    if (shared->unk3114 >= 0x80) {
        shared->unk3114 = 0;
    }
    return 1;
}
