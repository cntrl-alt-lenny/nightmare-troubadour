#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Script Script;

typedef struct {
    char pad0[8];
    int unk8;
} UnkInfo;

typedef struct {
    char pad0[0x10];
    UnkInfo *unk10;
    short id;
    u16 unk16_0 : 1;
    u16 unk16_1 : 1;
} Node;

typedef struct {
    Node *node;
    int depth;
} UnkRow;

typedef struct {
    Script *script;
    char pad4[0x20];
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    char pad38[0xc];
    int unk44;
    char pad48[0x24];
    UnkRow *unk6C;
    int unk70;
} UnkStruct;

typedef struct {
    int unk0;
    u32 language : 3;
    u32 unk4_3 : 29;
    char pad8[0xc7c];
    u32 unkC84[2];
    u32 unkC8C[2];
} Struct_02096fa8;

typedef struct {
    char pad0[0x20];
    u32 flags;
} TextState;

extern Struct_02096fa8 data_02096fa8;
extern int data_ov006_021bf194[];
extern int data_ov006_021bf17c[];
extern TextState data_02093df0;
extern void *G2S_GetBG3CharPtr(void);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern char *GameText_Get(int id);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern int func_02000d5c(const char *string, int size);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern int Text_GetWidthWithSpaces(char *string, int size, int spaceWidth);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_ov006_021bba3c(UnkStruct *self) {
    int limit;
    int flags;
    int i;
    int id;
    int language = data_02096fa8.language;
    int x;
    char *tiles = (char *)G2S_GetBG3CharPtr() + 0xa0;

    MI_CpuClearFast(tiles + 0xae0, 0x3a00);
    for (i = 0; i < 8; i++) {
        int row = i + ((self->unk24 == 0 ? self->unk30 : self->unk34) + 1);
        UnkRow *entry;
        int y = i * 16 + 0x30;
        void *object;
        char *string;

        if (row >= self->unk70) {
            ScriptObject_SetValue(Script_FindObject(self->script, 5, i * 3), 0, 0);
            ScriptObject_SetValue(Script_FindObject(self->script, 5, i * 3 + 1), 0, 0);
            ScriptObject_SetValue(Script_FindObject(self->script, 5, i * 3 + 2), 0, 0);
            continue;
        }

        entry = &self->unk6C[row];
        id = entry->node->id;
        x = (entry->depth - 1) * 12 + 0x20;
        object = Script_FindObject(self->script, 5, i * 3);
        ScriptObject_SetValue(object, 2, i * 3);
        if (entry->depth == 1) {
            flags = 0xe5;
            if (self->unk44) {
                flags |= 2;
            }
            if (entry->node->unk16_0) {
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
        if (entry->depth == 1) {
            flags = 0xe1;

            if (self->unk44) {
                flags |= 2;
            }
            ScriptObject_SetValue(object, 3, x + 0x10);
            ScriptObject_SetValue(object, 4, y);
            ScriptObject_SetValue(object, 12, 3);
            ScriptObject_SetValue(object, 13, 0);
            ScriptObject_SetValue(object, 0, flags);
        } else if (entry->depth == 2) {
            flags = 0xe1;

            if (self->unk44) {
                flags |= 2;
            }
            ScriptObject_SetValue(object, 3, x - 3);
            ScriptObject_SetValue(object, 4, y + 4);
            ScriptObject_SetValue(object, 12, 0);
            ScriptObject_SetValue(object, 13, (data_02096fa8.unkC8C[id / 32] & (1 << (id % 32))) ? 0x2a : (data_02096fa8.unkC84[id / 32] & (1 << (id % 32))) ? 0x29 : 0x28);
            ScriptObject_SetValue(object, 0, flags);
        } else {
            ScriptObject_SetValue(object, 0, 0);
        }

        object = Script_FindObject(self->script, 5, i * 3 + 2);
        ScriptObject_SetValue(object, 2, i * 3 + 2);
        if (!entry->node->unk16_1) {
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

        string = GameText_Get(entry->node->unk10->unk8 + 0x28a);
        if (data_02096fa8.language == 0) {
            Text_SetSpaceWidth(&data_02093df0, 6);
            limit = ((1 << (id % 32)) & data_02096fa8.unkC84[id / 32]) ? 0xa8 : 0x9c;
            Text_SetSpacing(&data_02093df0, func_02000d5c(string, 12) > limit ? 11 : 12, 12);
        } else {
            int width;

            Text_SetSpaceWidth(&data_02093df0, 4);
            width = Text_GetWidthWithSpaces(string, 12, 4);
            if (width > 0xae || width <= 0) {
                Text_SetSpaceWidth(&data_02093df0, 2);
                width = Text_GetWidthWithSpaces(string, 12, 2);
                if (width > 0xae || width <= 0) {
                    Text_SetSpaceWidth(&data_02093df0, 1);
                }
            }
            Text_SetSpacing(&data_02093df0, 0, 12);
        }
        data_02093df0.flags |= 0x800000;
        Text_Draw(&data_02093df0, string, tiles, x + (entry->depth == 1 ? 0x24 : 8), y - 0x15, 12);
        data_02093df0.flags &= ~0x800000;
        Text_SetSpaceWidth(&data_02093df0, -1);
    }
    return 1;
}
