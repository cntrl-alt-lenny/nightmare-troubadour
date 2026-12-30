typedef struct {
    unsigned int unk0;
    int unk4;
    char pad8[0xe0];
} UnkOv022Deck;

typedef struct {
    char unk0;
    char unk1[0x17];
    UnkOv022Deck unk18;
} UnkOv022Entry;

extern char data_02094d3c[2][0x18];
extern char data_02094d3a[2];
extern UnkOv022Deck data_02094d80[2];
extern char *strcpy(char *dst, const char *src);
extern void Copy32(const void *src, void *dst, unsigned int size);

void func_02012060(int player, UnkOv022Entry *destination) {
    destination->unk0 = data_02094d3a[player];
    strcpy(destination->unk1, data_02094d3c[player]);
    Copy32(&data_02094d80[player], &destination->unk18, sizeof(UnkOv022Deck));
}
