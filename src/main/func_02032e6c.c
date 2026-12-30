typedef struct {
    short unk0;
    unsigned char unk2;
    unsigned char unk3;
} AdpcmState;

typedef struct {
    int unk0;
    AdpcmState unk4;
} AdpcmSlot;

typedef struct {
    char pad0[0x40];
    AdpcmSlot unk40[8];
} StreamData;

typedef struct {
    char pad0[0x78];
    StreamData *unk78;
} StreamPlayer;

int func_02032e6c(StreamPlayer *player, AdpcmState *out, int key, int channel) {
    int i;
    AdpcmSlot *slot = player->unk78->unk40;

    for (i = 0; i < 8; i++, slot++) {
        if (slot->unk0 == key && slot->unk4.unk3 == channel) {
            out->unk0 = slot->unk4.unk0;
            out->unk2 = slot->unk4.unk2;
            out->unk3 = channel;
            return 1;
        }
    }
    return 0;
}
