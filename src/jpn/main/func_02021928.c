typedef unsigned short u16;

typedef struct {
    char pad0[0x166];
    u16 unk166_0 : 8;
    u16 lightMask : 4;
    u16 unk166_12 : 4;
} ScriptModel;

int func_02021928(ScriptModel *model, int index, int on) {
    if (index < 0) {
        model->lightMask = on ? 15 : 0;
    } else if (on) {
        model->lightMask = model->lightMask | (1 << index);
    } else {
        model->lightMask = model->lightMask & ~(1 << index);
    }
    return 1;
}
