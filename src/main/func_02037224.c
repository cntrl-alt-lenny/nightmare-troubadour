#include "game/library_objects.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Unk02037224 {
    char pad0[8];
    G3dAnmObj *unk8;
    char padC[4];
    G3dAnmObj *unk10;
    char pad14[4];
    G3dAnmObj *unk18;
    char pad1C[0x20];
    u32 unk3C[2];
    u32 unk44[2];
    u32 unk4C[2];
} Unk02037224;

extern void func_020372c0(u32 *bits, G3dAnmObj *obj);
extern void func_02037338(G3dAnmObj **list, G3dAnmObj *obj);

void func_02037224(Unk02037224 *render, G3dAnmObj *obj) {
    switch (obj->data->header[0]) {
    case 'M':
        func_020372c0(render->unk3C, obj);
        func_02037338(&render->unk8, obj);
        return;
    case 'J':
        func_020372c0(render->unk44, obj);
        func_02037338(&render->unk10, obj);
        return;
    case 'V':
        func_020372c0(render->unk4C, obj);
        func_02037338(&render->unk18, obj);
        return;
    }
}
