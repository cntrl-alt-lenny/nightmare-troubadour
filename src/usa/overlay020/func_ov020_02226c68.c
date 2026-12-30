#include "../game/ov020_effects.h"

int func_ov020_02226c68(Ov020Node *node, void *unusedContext) {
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
