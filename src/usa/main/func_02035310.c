#include "game/types.h"
#include "../game/library_objects.h"

typedef void (*AnmInitFunc)(G3dAnmObj *obj, struct G3dAnmData *header, void *model);

typedef struct AnmInitKey {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u32 unk4;
} AnmInitKey;

typedef struct AnmInitEntry {
    AnmInitFunc unk0;
    u32 unk4;
} AnmInitEntry;

extern u32 data_02091ea4;
extern AnmInitKey data_02091ec8[];
/* The function member of the same table, which has a symbol of its own. */
extern AnmInitEntry data_02091ecc[];

void func_02035310(G3dAnmObj *obj, struct G3dAnmData *header, void *model, void *texture) {
    u32 i;

    obj->unk00 = 0;
    obj->data = header;
    obj->next = 0;
    obj->priority = 0x7f;
    obj->weight = 0x1000;
    obj->texture = texture;
    for (i = 0; i < data_02091ea4; i++) {
        if (header->category == data_02091ec8[i].unk0 && header->subtype == data_02091ec8[i].unk2) {
            data_02091ecc[i].unk0(obj, header, model);
            return;
        }
    }
}
