typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x68];
    u32 unk68_0 : 1;
    u32 unk68_1 : 1;
    u32 unk68_2 : 30;
} ScriptModelResource;

typedef struct {
    char pad0[0xb0];
    ScriptModelResource *unkB0;
    char padB4[0xb2];
    u16 active : 1;
    u16 unk166_1 : 1;
    u16 unk166_2 : 1;
    u16 unk166_3 : 13;
} ScriptModel;

int func_02022d08(ScriptModel *model) {
    if (model->active) {
        if (model->unk166_2) {
            return 1;
        }
        if (model->unkB0 != 0) {
            return model->unkB0->unk68_1 == 0;
        }
    }
    return 0;
}
