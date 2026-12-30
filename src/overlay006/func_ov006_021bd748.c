typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Node {
    struct Node *parent;
    struct Node *child;
    int unk8;
    struct Node *next;
    char pad10[4];
    short id;
    u16 unk16_0 : 1;
    u16 unk16_1 : 1;
} Node;

typedef struct {
    Node *node;
    int depth;
} NodeEntry;

typedef struct {
    char pad0[8];
    int unk8;
    char padC[0x1c];
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    char pad38[8];
    int unk40;
    char pad44[0x28];
    NodeEntry *unk6C;
} UnkStruct;

typedef struct {
    void *script;
    char pad4[0x10];
    int unk14;
    char pad18[0x28];
    union {
        int id;
        char *data;
    } unk40;
    char pad44[0x10];
    int unk54;
} UnkStruct2;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern UnkStruct2 data_ov006_021c03f4;
extern Unk02094c60 data_02094c60;
extern u32 data_02097c0c[];

extern int func_02006590(void);
extern int func_ov006_021bcc84(UnkStruct *self);
extern int func_ov006_021bc138(UnkStruct *self);

static inline int IsBusy(UnkStruct2 *state) {
    if (state->unk40.id != 0 && *state->unk40.data != 0) {
        return 1;
    }
    return 0;
}

int func_ov006_021bd748(UnkStruct *self) {
    u16 keys = data_02094c60.unk44;
    UnkStruct2 *state = &data_ov006_021c03f4;

    if ((!IsBusy(state) && ((keys & 1) || func_02006590())) || (keys & 2)) {
        int id;

        self->unk8 = 0;
        self->unk40 = 1;
        id = self->unk6C[self->unk30 + 1 + self->unk28].node->id;
        data_02097c0c[id / 32] |= 1 << (id % 32);
        func_ov006_021bcc84(self);
        func_ov006_021bc138(self);
    } else if ((keys & 0x301) || func_02006590()) {
        data_ov006_021c03f4.unk14 = 1;
    }
    return 1;
}
