#include "../game/ov006_shared.h"

typedef unsigned short u16;

int func_ov006_021ba8bc(Ov006_021bb7dc *self, Ov006_021bd748 *node, int store, int depth) {
    if (node->id >= 0 || node->child != 0) {
        if (store != 0) {
            Ov006NodeEntry *entries = self->unk6C;
            int count = self->unk74;

            entries[count].node = node;
            entries[count].depth = depth;
        }
        self->unk74++;
    }
    if (node->child != 0 && node->unk16_0) {
        func_ov006_021ba8bc(self, node->child, store, depth + 1);
    }
    if (node->next != 0) {
        func_ov006_021ba8bc(self, node->next, store, depth);
    }
    return 1;
}
