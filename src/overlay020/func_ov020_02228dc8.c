typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 kind : 4;
    u16 parameter : 4;
    u16 unk2_8 : 8;
} Ov020Node;

int func_ov020_02228dc8(Ov020Node *node) {
    switch (node->kind) {
    case 10:
    case 11:
        return 1;
    case 6:
    case 7:
        return (node->parameter & 1) > 0;
    default:
        return 0;
    }
}
