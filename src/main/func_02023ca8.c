typedef unsigned short u16;

typedef struct {
    void *unk0;
    char pad4[0x162];
    u16 unk166_0 : 1;
    u16 unk166_1 : 1;
    u16 unk166_2 : 1;
} ScriptModel;

extern int func_02022d0c(ScriptModel *model);
extern int func_0202226c(ScriptModel *model);

int func_02023ca8(ScriptModel *model) {
    if (model->unk0 == 0) {
        return 0;
    }
    if (model->unk166_2) {
        func_02022d0c(model);
    } else {
        func_0202226c(model);
    }
    model->unk0 = 0;
    return 1;
}
