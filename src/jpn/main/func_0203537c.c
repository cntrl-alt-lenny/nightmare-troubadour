typedef unsigned char u8;

typedef struct Model {
    char pad0[0x17];
    u8 unk17;
    u8 unk18;
} Model;

int func_0203537c(const u8 *anm, const Model *model) {
    switch (*anm) {
    case 'M':
        return (model->unk18 * 2 + 0x1c) & ~3;
    case 'J':
    case 'V':
        return (model->unk17 * 2 + 0x1c) & ~3;
    }
    return 0;
}
