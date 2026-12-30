#include "game/shared_scene.h"
#include "game/ov006_shared.h"

typedef struct Script Script;

extern char data_02092970[];
extern int func_ov006_021bcac0(Ov006_021bb7dc *self);
extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov006_021be27c(Ov006_021bb7dc *self) {
    int i;
    enum { MODE_A, MODE_B } mode;
    void *object;
    Ov006_021bd748 *node;

    self->unk24 = self->unk10 != 0;
    if (self->unk10 == 1) {
        node = func_ov006_021bcf00(self, gSharedState.puzzle);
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
            if (id == gSharedState.puzzle) {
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
