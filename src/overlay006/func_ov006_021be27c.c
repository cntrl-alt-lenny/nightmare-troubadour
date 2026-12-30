typedef unsigned short u16;
typedef struct Script Script;

typedef struct Node {
    struct Node *parent;
    char pad4[0x10];
    short id;
    u16 unk16_0 : 1;
} Node;

typedef struct {
    Node *node;
    int depth;
} NodeEntry;

typedef struct {
    Script *script;
    char pad4[0xc];
    int unk10;
    char pad14[0x10];
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    char pad38[0x18];
    int unk50;
    char pad54[0x18];
    NodeEntry *unk6C;
    int unk70;
} UnkStruct;

typedef struct {
    char pad0[0xb74];
    int unkB74;
} Struct_02094160;

extern Struct_02094160 gSharedState;
extern char data_02092970[];
extern void *func_ov006_021bcf00(UnkStruct *self, int arg);
extern int func_ov006_021bcac0(UnkStruct *self);
extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov006_021be27c(UnkStruct *self) {
    int i;
    enum { MODE_A, MODE_B } mode;
    void *object;
    Node *node;

    self->unk24 = self->unk10 != 0;
    if (self->unk10 == 1) {
        node = func_ov006_021bcf00(self, gSharedState.unkB74);
        if (node) {
            while ((node = node->parent) != 0) {
                node->unk16_0 = 1;
            }
        }
    }
    mode = self->unk24 == 0 ? MODE_A : MODE_B;
    self->unk50 = mode;
    func_ov006_021bcac0(self);
    if (self->unk10 == 1) {
        for (i = 1; i < self->unk70; i++) {
            int id = self->unk6C[i].node->id;
            if (id == gSharedState.unkB74) {
                self->unk2C = i - 1;
                self->unk34 = 0;
                while (self->unk2C >= 8) {
                    self->unk2C--;
                    self->unk34++;
                }
                break;
            }
        }
    }
    if (!self->script) {
        self->script = func_0201f130(data_02092970);
        Script_Start(self->script);
    }
    object = Script_FindObject(self->script, 4, 0);
    ScriptObject_SetValue(object, 0, 1);
    object = Script_FindObject(self->script, 4, 1);
    ScriptObject_SetValue(object, 0xe, self->unk24);
    ScriptObject_SetValue(object, 0, 0x301);
    return 1;
}
