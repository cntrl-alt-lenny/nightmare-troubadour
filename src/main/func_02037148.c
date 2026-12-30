typedef struct Node Node;

typedef struct {
    Node *head;
    int unk4;
} UnkEntry;

typedef struct {
    int unk0;
    int unk4;
    UnkEntry unk8;
    UnkEntry unk10;
    UnkEntry unk18;
} UnkObj;

extern int func_020371b0(Node **list, Node *node);

void func_02037148(UnkObj *obj, Node *arg) {
    if (func_020371b0(&obj->unk8.head, arg) != 0 || func_020371b0(&obj->unk10.head, arg) != 0 ||
        func_020371b0(&obj->unk18.head, arg) != 0) {
        obj->unk0 |= 0x10;
    }
}
