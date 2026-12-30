typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[0x34];
} TextState;

typedef struct {
    u8 language;
    char string[0xff];
} UnkText;

typedef struct {
    char unk0;
    char pad1[3];
    UnkText unk4;
} UnkEntry;

typedef struct {
    UnkEntry unk0[30];
} UnkPage;

typedef struct {
    char pad0[0x19c];
    UnkPage unk19c[2];
    char pad3e8c[0x64e4];
    int unka370;
    char pada374[0x1ad8];
    TextState unkbe4c;
    char padbe80[0x18];
    u32 unkbe98;
} UnkOv001;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

extern UnkOv001 data_ov001_022631e8;
extern Struct_02096fa8 data_02096fa8;
extern void *Vram_GetSubBg1TileBase(void);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

void func_ov001_02261968(int flags, int first, int selected, int arg3) {
    UnkOv001 *work = &data_ov001_022631e8;
    char *tiles;
    TextState *text;
    int count;
    int i;
    UnkText *entry;

    if (!(flags & 8)) {
        return;
    }
    count = work->unkbe98 >= 6 ? 6 : work->unkbe98;
    text = &work->unkbe4c;
    tiles = (char *)Vram_GetSubBg1TileBase() + 0x820;
    for (i = 0; i < count; i++) {
        if ((work->unk19c + work->unka370 - 1)->unk0[first + i].unk0 != -1) {
            entry = &work->unk19c[work->unka370 - 1].unk0[first + i].unk4;
            Text_SetWidthModeForLanguage(entry->language);
            Text_Draw(text, entry->string, tiles, 1, i * 0x14 + 1, 0xc);
        }
    }
    Text_SetWidthModeForLanguage(data_02096fa8.language);
}
