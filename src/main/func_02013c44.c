typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkc[80];
    u16 unkac[15];
    u16 unkca[15];
} UnkOv022Deck;

extern UnkOv022Deck data_020975c0;

int func_02013c44(int id) {
    u32 i;
    int count = 0;
    UnkOv022Deck *deck = &data_020975c0;

    for (i = 0; i < deck->unk0; i++) {
        if (id == deck->unkc[i]) {
            count++;
        }
    }
    for (i = 0; i < deck->unk4; i++) {
        if (id == deck->unkac[i]) {
            count++;
        }
    }
    for (i = 0; i < deck->unk8; i++) {
        if (id == deck->unkca[i]) {
            count++;
        }
    }
    return count;
}
