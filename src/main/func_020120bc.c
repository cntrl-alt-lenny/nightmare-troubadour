typedef struct {
    unsigned int unk0;
    int unk4;
    char pad8[0xe0];
} UnkOv022Deck;

typedef struct {
    unsigned char unk0;
    char unk1[0x17];
    UnkOv022Deck unk18;
} UnkOv022Entry;

extern char data_02094d3c[2][0x18];
extern char data_02094d3a[2];
extern UnkOv022Deck data_02094d80[2];
extern char *strcpy(char *dst, const char *src);
extern void Copy32(const void *src, void *dst, unsigned int size);

void func_020120bc(int player, const UnkOv022Entry *source) {
    data_02094d3a[player] = source->unk0;
    strcpy(data_02094d3c[player], source->unk1);
    Copy32(&source->unk18, &data_02094d80[player], sizeof(UnkOv022Deck));
}
