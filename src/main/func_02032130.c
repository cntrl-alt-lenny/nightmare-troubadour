typedef struct {
    char pad0[0x78];
    void *unk78;
    void *unk7c;
    void *unk80;
    void *unk84;
} StreamPlayer;

extern void *data_021ab74c;
extern void NNS_FndFreeToExpHeap(char *heap, int block);

void func_02032130(StreamPlayer *player) {
    if (player->unk78) {
        NNS_FndFreeToExpHeap((char *)data_021ab74c, (int)player->unk78);
        player->unk78 = 0;
    }
    if (player->unk7c) {
        NNS_FndFreeToExpHeap((char *)data_021ab74c, (int)player->unk7c);
        player->unk7c = 0;
    }
    if (player->unk80) {
        NNS_FndFreeToExpHeap((char *)data_021ab74c, (int)player->unk80);
        player->unk80 = 0;
    }
    if (player->unk84) {
        NNS_FndFreeToExpHeap((char *)data_021ab74c, (int)player->unk84);
        player->unk84 = 0;
    }
}
