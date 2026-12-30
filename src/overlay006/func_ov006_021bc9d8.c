#include "game/ov006_shared.h"

typedef unsigned short u16;

int func_ov006_021bc9d8(Ov006_021bc9d8 *self, Ov006_021bc9d8_2 *node, int store, int depth) {
    if (node->id >= 0 || node->child != 0) {
        if (store != 0) {
            Ov006NodeEntry_2 *entries = self->unk6C;
            int count = self->unk74;

            entries[count].node = node;
            entries[count].depth = depth;
        }
        self->unk74++;
    }
    if (node->child != 0 && node->unk16_0) {
        func_ov006_021bc9d8(self, node->child, store, depth + 1);
    }
    if (node->next != 0) {
        func_ov006_021bc9d8(self, node->next, store, depth);
    }
    return 1;
}
