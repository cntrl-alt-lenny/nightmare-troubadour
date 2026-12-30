typedef struct {
    int unk0;
} ScriptObjectState;

int func_020208b8(ScriptObjectState *object) {
    if (object->unk0 == 0) {
        return 0;
    }
    object->unk0 = 0;
    return 1;
}
