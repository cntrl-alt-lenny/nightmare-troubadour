typedef struct {
    int unk0;
} ScriptObjectState;

int func_020206c8(ScriptObjectState *object) {
    if (object->unk0 == 0) {
        return 0;
    }
    object->unk0 = 0;
    return 1;
}
