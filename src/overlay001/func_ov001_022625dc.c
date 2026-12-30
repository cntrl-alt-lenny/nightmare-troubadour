typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    int unk4;
    char pad8[0xe0];
} UnkOv022Deck;

typedef struct {
    char unk0[0x18];
    UnkOv022Deck unk18;
} DeckRecord;

typedef struct {
    int unk0 : 8;
    u32 unk1_0 : 1;
    u32 unk1_1 : 1;
    u32 unk1_2 : 8;
    DeckRecord unk4;
} DeckSlot;

typedef struct {
    char pad0[0x19c];
    DeckSlot unk19c[2][30];
    char pad3e8c[0x64d0];
    u8 unka35c[2];
} UnkOv001;

extern UnkOv001 data_ov001_022631e8;
extern int func_02007cc0(int index);
extern int func_02007aa4(int index, int slot, DeckRecord *record);
extern int func_02012118(UnkOv022Deck *deck);

void func_ov001_022625dc(void) {
    UnkOv001 *work = &data_ov001_022631e8;
    int mask;
    int max;
    int j;
    int i;
    int count;

    for (i = 0; i < 2; i++) {
        mask = func_02007cc0(i);
        max = i == 0 ? 15 : 30;
        count = 0;
        for (j = 0; j < max; j++) {
            DeckSlot *slot = &work->unk19c[i][j];
            DeckRecord *record = &slot->unk4;

            if ((mask & (1 << j)) && func_02007aa4(i, j, record)) {
                slot->unk1_2 = func_02012118(&record->unk18);
                slot->unk0 = j;
                slot->unk1_0 = record->unk18.unk4 != 0 ? 1 : 0;
                slot->unk1_1 = i;
                count++;
            } else {
                slot->unk0 = -1;
            }
        }
        work->unka35c[i] = count;
    }
}
