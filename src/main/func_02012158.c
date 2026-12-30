typedef struct {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    unsigned short unkC[80];
    unsigned short unkAC[15];
    unsigned short unkCA[15];
} DeckCards;

extern int func_020122c8(DeckCards *deck);

int func_02012158(DeckCards *deck) {
    int i, j;
    int result = func_020122c8(deck);

    for (i = 0; i < deck->unk0; i++) {
        if (!deck->unkC[i]) {
            for (j = i + 1; j < deck->unk0; j++) {
                if (deck->unkC[j]) {
                    deck->unkC[i] = deck->unkC[j];
                    deck->unkC[j] = 0;
                    break;
                }
            }
            if (j == deck->unk0) {
                break;
            }
        }
    }
    deck->unk0 = i;

    for (i = 0; i < deck->unk4; i++) {
        if (!deck->unkAC[i]) {
            for (j = i + 1; j < deck->unk4; j++) {
                if (deck->unkAC[j]) {
                    deck->unkAC[i] = deck->unkAC[j];
                    deck->unkAC[j] = 0;
                    break;
                }
            }
            if (j == deck->unk4) {
                break;
            }
        }
    }
    deck->unk4 = i;

    for (i = 0; i < deck->unk8; i++) {
        if (!deck->unkCA[i]) {
            for (j = i + 1; j < deck->unk8; j++) {
                if (deck->unkCA[j]) {
                    deck->unkCA[i] = deck->unkCA[j];
                    deck->unkCA[j] = 0;
                    break;
                }
            }
            if (j == deck->unk8) {
                break;
            }
        }
    }
    deck->unk8 = i;
    return result;
}
