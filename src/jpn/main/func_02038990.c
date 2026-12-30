typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Model {
    int unk0;
    int unk4;
    u32 unk8;
    char padC[0xc];
    u8 unk18;
} Model;

extern void func_02038af8(Model *model, u32 index, int value);

void func_02038990(Model *model, int value) {
    u32 i;

    for (i = 0; i < model->unk18; i++) {
        func_02038af8(model, i, value);
    }
}
