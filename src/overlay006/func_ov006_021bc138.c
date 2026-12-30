#include "game/memory_clear.h"
#include "game/ov006_shared.h"
#include "game/save.h"
#include "game/text.h"

typedef struct Script Script;

extern int data_ov006_021bf164[];
extern int data_ov006_021bf194[];
extern int data_ov006_021bf17c[];
extern TextState data_02093df0;

extern void *G2S_GetBG3CharPtr(void);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern char *func_02026d90(int arg0);
extern int func_02000d5c(const char *text, int size);
extern int Text_GetWidthWithSpaces(char *string, int size, int spaceWidth);

int func_ov006_021bc138(Ov006_021bb7dc *self) {
    int flags;
    int i;
    int id;
    int language = gSave.language;
    int x;
    char *tiles = (char *)G2S_GetBG3CharPtr() + 0xa0;

    MI_CpuClearFast(tiles + 0xae0, 0x3a00);
    for (i = 0; i < 8; i++) {
        int index = i + ((self->unk24 == 0 ? self->unk30 : self->unk34) + 1);

        if (index >= self->unk70) {
            ScriptObject_SetValue(Script_FindObject(self->script, 5, i * 3), 0, 0);
            ScriptObject_SetValue(Script_FindObject(self->script, 5, i * 3 + 1), 0, 0);
            ScriptObject_SetValue(Script_FindObject(self->script, 5, i * 3 + 2), 0, 0);
        } else {
            Ov006NodeEntry *row = &self->unk6C[index];
            int y = i * 16 + 0x30;
            void *object;
            char *string;

            id = row->node->id;
            x = (row->depth - 1) * 6 + 0x20;
            object = Script_FindObject(self->script, 5, i * 3);
            ScriptObject_SetValue(object, 2, i * 3);
            if (row->depth == 1 || row->depth == 2) {
                flags = 0xe5;
                if (self->unk44) {
                    flags |= 2;
                }
                if (row->node->unk16_0) {
                    flags |= 8;
                }
                ScriptObject_SetValue(object, 3, x + 4);
                ScriptObject_SetValue(object, 4, y + 4);
                ScriptObject_SetValue(object, 12, 5);
                ScriptObject_SetValue(object, 13, 0);
                ScriptObject_SetValue(object, 0, flags);
            } else {
                ScriptObject_SetValue(object, 0, 0);
            }

            object = Script_FindObject(self->script, 5, i * 3 + 1);
            ScriptObject_SetValue(object, 2, i * 3 + 1);
            if (row->depth == 1) {
                flags = 0xe1;
                if (self->unk44) {
                    flags |= 2;
                }
                ScriptObject_SetValue(object, 3, x + 0x10);
                ScriptObject_SetValue(object, 4, y);
                ScriptObject_SetValue(object, 12, data_ov006_021bf164[row->node->unk10->unk0]);
                ScriptObject_SetValue(object, 13, 0);
                ScriptObject_SetValue(object, 0, flags);
            } else if (row->depth == 3) {
                flags = 0xe1;
                if (self->unk44) {
                    flags |= 2;
                }
                ScriptObject_SetValue(object, 3, x - 3);
                ScriptObject_SetValue(object, 4, y + 4);
                ScriptObject_SetValue(object, 12, 0);
                ScriptObject_SetValue(object, 13, ((1u << (id % 32)) & gSave.unkc64[id / 32]) ? 0x26 : 0x25);
                ScriptObject_SetValue(object, 0, flags);
            } else {
                ScriptObject_SetValue(object, 0, 0);
            }

            object = Script_FindObject(self->script, 5, i * 3 + 2);
            ScriptObject_SetValue(object, 2, i * 3 + 2);
            if (!row->node->unk16_1) {
                flags = 0xe1;
                if (self->unk44) {
                    flags |= 2;
                }
                ScriptObject_SetValue(object, 3, data_ov006_021bf194[language] + 0x11);
                ScriptObject_SetValue(object, 4, y + 5);
                ScriptObject_SetValue(object, 12, data_ov006_021bf17c[language]);
                ScriptObject_SetValue(object, 13, 0);
                ScriptObject_SetValue(object, 0, flags);
            } else {
                ScriptObject_SetValue(object, 0, 0);
            }

            if (row->depth != 3) {
                string = GameText_Get(row->node->unk10->unk8 + 0x28a);
            } else {
                string = func_02026d90(row->node->unk10->unk8);
            }
            if (gSave.language == 0) {
                Text_SetSpaceWidth(&data_02093df0, 6);
                Text_SetSpacing(&data_02093df0, func_02000d5c(string, 12) > 0x9c ? 10 : 12, 12);
            } else {
                int width;

                Text_SetSpaceWidth(&data_02093df0, 4);
                width = Text_GetWidthWithSpaces(string, 12, 4);
                if (width > 0xb4 || width <= 0) {
                    Text_SetSpaceWidth(&data_02093df0, 2);
                }
                Text_SetSpacing(&data_02093df0, 0, 12);
            }
            data_02093df0.unk20_23 = 1;
            Text_Draw(&data_02093df0, string, tiles,
                      x + (row->depth == 1 ? 0x24 : row->depth == 2 ? 0xe : 8), y - 0x15, 12);
            data_02093df0.unk20_23 = 0;
            Text_SetSpaceWidth(&data_02093df0, -1);
        }
    }
    return 1;
}
