typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    int unk4;
    char pad8[0xe0];
} Deck;

typedef struct {
    u8 unk0;
    char unk1[0x17];
    Deck unk18;
} NamedDeck;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;

extern void Recipe_DoNothing(void);
extern int func_02007b34(int index, NamedDeck *entry);
extern char *func_02012c24(int index);
extern char *strcpy(char *dst, const char *src);
extern void *func_02012c3c(int index);
extern int func_02012b20(Deck *deck, void *id);

int func_02007aa4(int group, int index, NamedDeck *recipe) {
    Recipe_DoNothing();
    switch (group) {
    case 0:
        return func_02007b34(index, recipe);
    case 1:
        recipe->unk0 = data_02096fa8.unk4_0;
        strcpy(recipe->unk1, func_02012c24(index));
        return func_02012b20(&recipe->unk18, func_02012c3c(index));
    default:
        return 0;
    }
}
