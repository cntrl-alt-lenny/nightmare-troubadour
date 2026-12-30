typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Item {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    int unk8;
    int unkC;
} Item;

typedef struct Node {
    struct Node *parent;
    struct Node *child;
    struct Node *prev;
    struct Node *next;
    Item *unk10;
    s16 unk14;
    u16 unk16_0 : 1;
    u16 unk16_1 : 15;
} Node;

typedef struct Menu {
    char pad0[0x50];
    int unk50;
    Node *unk54;
    Node *unk58;
    int unk5C;
    int unk60;
} Menu;

typedef struct Struct_02096fa8 {
    char pad0[0xc64];
    u32 unkC64[8];
    u32 unkC84[2];
} Struct_02096fa8;

typedef struct Unk_020974a8 {
    char pad0[0xf4];
    u16 unkF4;
} Unk_020974a8;

extern int data_ov006_021bf170[3];
extern Item data_ov006_021bf1d4[3];
extern Item data_ov006_021bf204[3];
extern Item data_ov006_021bf284[36];
extern Item data_ov006_021bf4c4[3][12];
extern Item data_ov006_021bf704[192];
extern Struct_02096fa8 data_02096fa8;
extern Unk_020974a8 data_020974a8;

extern Node *func_ov006_021bcfac(Menu *self);
extern int func_ov006_021bcf20(void *self, Node *node, Node *added, int depth);
extern int func_02018ce0(void);
extern int func_020274c8(int arg0);

int func_ov006_021bd00c(Menu *self) {
    Node *added;
    Node *node;
    int ok;
    Item *item;
    int i;
    int j;

    if (self->unk50 == 0) {
        self->unk54 = func_ov006_021bcfac(self);
        self->unk54->unk14 = -1;
        self->unk54->unk10 = 0;
        self->unk54->unk16_0 = 1;
        for (i = 0; i < 3; i++) {
            node = func_ov006_021bcfac(self);
            node->unk14 = -1;
            node->unk10 = &data_ov006_021bf204[i];
            func_ov006_021bcf20(self, self->unk54, node, 0);
            for (j = 0; j < data_ov006_021bf170[i]; j++) {
                added = func_ov006_021bcfac(self);
                added->unk14 = -1;
                added->unk10 = &data_ov006_021bf4c4[i][j];
                func_ov006_021bcf20(self, node, added, 0);
            }
        }
        self->unk5C = 0;
        for (i = 0; i < sizeof(data_ov006_021bf704) / sizeof(data_ov006_021bf704[0]); i++) {
            item = &data_ov006_021bf704[i];
            ok = 1;
            switch (item->unk4) {
            case 0:
                break;
            case 1:
                ok = func_02018ce0() > 2 ? ok : 0;
                break;
            case 2:
                ok = func_02018ce0() > 7 ? ok : 0;
                break;
            case 3:
                ok = func_02018ce0() == 10 ? ok : 0;
                break;
            case 4: {
                s16 index = item->unk6 - 0x1386;
                if ((u16)index <= 2) {
                    ok = func_020274c8(0x1386) || func_020274c8(0x1387) || func_020274c8(0x1388);
                } else {
                    ok = func_020274c8(item->unk6);
                }
                break;
            }
            }
            if (ok) {
                added = func_ov006_021bcfac(self);
                added->unk14 = i;
                added->unk10 = item;
                node = self->unk54->child;
                for (j = 0; j < item->unk0; j++) {
                    node = node->next;
                }
                node = node->child;
                for (j = 0; j < item->unk2; j++) {
                    node = node->next;
                }
                func_ov006_021bcf20(self, node, added, 0);
                if (((1 << (i % 32)) & data_02096fa8.unkC64[i / 32]) == 0) {
                    self->unk5C = 1;
                }
            }
        }
    } else {
        self->unk58 = func_ov006_021bcfac(self);
        self->unk58->unk14 = -1;
        self->unk58->unk10 = 0;
        self->unk58->unk16_0 = 1;
        for (i = 0; i < 3; i++) {
            added = func_ov006_021bcfac(self);
            added->unk14 = -1;
            added->unk10 = &data_ov006_021bf1d4[i];
            func_ov006_021bcf20(self, self->unk58, added, 0);
        }
        self->unk60 = 0;
        for (i = 0; i < sizeof(data_ov006_021bf284) / sizeof(data_ov006_021bf284[0]); i++) {
            item = &data_ov006_021bf284[i];
            ok = 1;
            if (item->unk4 == 5) {
                if (data_020974a8.unkF4 < item->unk6) {
                    ok = 0;
                }
            }
            if (ok) {
                added = func_ov006_021bcfac(self);
                added->unk14 = i;
                added->unk10 = item;
                node = self->unk58->child;
                for (j = 0; j < item->unk0; j++) {
                    node = node->next;
                }
                func_ov006_021bcf20(self, node, added, 0);
                if (((1 << (i % 32)) & data_02096fa8.unkC84[i / 32]) == 0) {
                    self->unk60 = 1;
                }
            }
        }
    }
    return 1;
}
