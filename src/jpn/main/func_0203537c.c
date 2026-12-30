#include "../game/library_objects.h"
typedef unsigned char u8;

int func_0203537c(const u8 *anm, const G3dModel *model) {
    switch (*anm) {
    case 'M':
        return (model->materialCount * 2 + 0x1c) & ~3;
    case 'J':
    case 'V':
        return (model->unk17 * 2 + 0x1c) & ~3;
    }
    return 0;
}
