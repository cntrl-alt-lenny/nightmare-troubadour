typedef struct Script Script;

typedef struct {
    short id;
    short unk2;
    short unk4;
    short unk6;
    short unk8;
    short unkA;
    short unkC;
    short unkE;
    short unk10;
    short unk12;
    char pad14[2];
    unsigned short unk16;
} Unk_0206c0e0;

typedef struct {
    Script *script;
    char pad4[8];
    int card;
    int shownModel;
    int timer;
    int isSecondView;
    int viewChanged;
} ModelView;

extern void *Script_FindObject(Script *script, int type, int index);
extern Unk_0206c0e0 *func_ov010_021be8b8(void *unused, int cardId);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int Script_GetSharedValue(int index);

int func_ov010_021be908(ModelView *view) {
    void *object;
    Unk_0206c0e0 *monster;
    int flags;
    int id;

    object = Script_FindObject(view->script, 3, 2);
    monster = func_ov010_021be8b8(view, view->card);
    if (monster && view->timer >= 15) {
        ScriptObject_SetValue(object, 15, monster->unk2);
        ScriptObject_SetValue(object, 16, monster->unk4);
        ScriptObject_SetValue(object, 14, monster->unk16);
        ScriptObject_SetValue(object, 10, monster->unk12);
        ScriptObject_SetValue(object, 3, view->isSecondView ? monster->unkC : monster->unk6);
        ScriptObject_SetValue(object, 4, view->isSecondView ? monster->unkE : monster->unk8);
        ScriptObject_SetValue(object, 5, view->isSecondView ? monster->unk10 : monster->unkA);
        id = monster->id;
        flags = 0x21;
        if (id != view->shownModel) {
            flags |= 0x400;
        }
        if (view->viewChanged) {
            view->viewChanged = 0;
            flags |= 0x80;
        }
        if (view->isSecondView) {
            flags |= 4;
        }
        view->shownModel = id;
    } else {
        view->shownModel = -1;
        flags = 0;
    }
    ScriptObject_SetValue(object, 0, flags);

    if (Script_GetSharedValue(0) & 2) {
        view->timer++;
    } else {
        view->timer = 0;
    }
    object = Script_FindObject(view->script, 3, 3);
    ScriptObject_SetValue(object, 0,!monster && view->card ? 1 : 0);
    return 1;
}
