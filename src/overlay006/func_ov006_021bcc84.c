#include "game/main_shared.h"
#include "game/ov006_shared.h"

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

extern Main_02096fa8 data_02096fa8;

extern void *func_ov006_021bcf00(Ov006_021bb7dc *self, int arg);
extern int func_ov006_021bcc2c(Ov006_021bb7dc *self, Node *node);

int func_ov006_021bcc84(Ov006_021bb7dc *self) {
    int i;
    Node *node;

    if (self->unk50 == 0) {
        for (i = 0; i < 0xc0U; i++) {
            node = func_ov006_021bcf00(self, i);
            if (node != 0) {
                node->unk16_1 = (data_02096fa8.unkC64[i / 32] & (1u << (i % 32))) ? 1 : 0;
            }
        }
        node = func_ov006_021bcf00(self, 0);
        if (node != 0) {
            node = node->parent;
            while (node != 0) {
                func_ov006_021bcc2c(self, node);
                if (node->next != 0) {
                    node = node->next;
                } else if (node->parent != 0 && node->parent->next != 0 && node->parent->next->child != 0) {
                    node = node->parent->next->child;
                } else {
                    node = 0;
                }
            }
        }
        node = func_ov006_021bcf00(self, 0);
        if (node != 0 && node->parent != 0) {
            for (node = node->parent->parent; node != 0; node = node->next) {
                func_ov006_021bcc2c(self, node);
            }
        }
    } else {
        for (i = 0; i < 0x24U; i++) {
            node = func_ov006_021bcf00(self, i);
            if (node != 0) {
                node->unk16_1 = (data_02096fa8.unkC84[i / 32] & (1u << (i % 32))) ? 1 : 0;
            }
        }
        node = func_ov006_021bcf00(self, 0);
        if (node != 0) {
            for (node = node->parent; node != 0; node = node->next) {
                func_ov006_021bcc2c(self, node);
            }
        }
    }
    return 1;
}
