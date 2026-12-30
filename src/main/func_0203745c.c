typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct AnmHeader {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} AnmHeader;

typedef struct AnmObj {
    int unk0;
    int unk4;
    AnmHeader *unk8;
    char padC[4];
    struct AnmObj *next;
    void *unk14;
    u8 unk18;
    u8 unk19;
    u16 unk1A[1];
} AnmObj;

typedef void (*AnmInitFunc)(AnmObj *obj, AnmHeader *header, void *model);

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

extern u32 data_02093764;
extern AnmInitKey data_02093788[];
/* The function member of the same table, which has a symbol of its own. */
extern AnmInitEntry data_0209378c[];

void func_0203745c(AnmObj *obj, AnmHeader *header, void *model, void *texture) {
    u32 i;

    obj->unk0 = 0;
    obj->unk8 = header;
    obj->next = 0;
    obj->unk18 = 0x7f;
    obj->unk4 = 0x1000;
    obj->unk14 = texture;
    for (i = 0; i < data_02093764; i++) {
        if (header->unk0 == data_02093788[i].unk0 && header->unk2 == data_02093788[i].unk2) {
            data_0209378c[i].unk0(obj, header, model);
            return;
        }
    }
}
