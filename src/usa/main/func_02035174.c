#include "../game/library_objects.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

void func_02035174(u32 *bits, G3dAnmObj *obj) {
    int i;

    while (obj != 0) {
        for (i = 0; i < obj->count; i++) {
            if (obj->map[i] & 0x100) {
                bits[i >> 5] |= 1u << (i & 0x1f);
            }
        }
        obj = obj->next;
    }
}
