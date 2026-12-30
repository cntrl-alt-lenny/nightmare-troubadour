typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    char pad4[3];
    u8 unk7;
} Unk021ab734;

typedef struct StreamPlayer {
    struct StreamPlayer **unk0;
    char pad4[0x64];
    int unk68;
    char pad6c[8];
    int unk74;
    void *unk78;
    void *unk7c;
    void *unk80;
    void *unk84;
    char pad88[0x24];
    u16 unkac;
    u8 unkae[2];
    u16 unkb0;
    char padb2[0x12];
} StreamPlayer;

extern Unk021ab734 *data_021ab734;
extern StreamPlayer data_021ad2a4[];
extern void *data_021ab74c;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, unsigned int requested, int align);
extern void func_02032130(StreamPlayer *player);

int func_02031fe0(StreamPlayer **owner, int index, int id, int position) {
    StreamPlayer *player;
    Unk021ab734 *entry;
    int channelCount;
    void *buffer;

    entry = &data_021ab734[id & 0xffff];
    player = &data_021ad2a4[index];

    player->unkac = entry->unk2;
    player->unk68 = position;
    player->unk74 = 0;
    player->unk78 = 0;
    player->unk7c = 0;
    player->unk80 = 0;
    player->unk84 = 0;
    player->unkae[0] = player->unkae[1] = 0xff;
    channelCount = 1;
    if (entry->unk7 & 0x40) {
        channelCount = 2;
    }

    buffer = NNS_FndAllocFromExpHeapEx(data_021ab74c, 0xa0, 4);
    if (buffer) {
        player->unk78 = buffer;

        buffer = NNS_FndAllocFromExpHeapEx(data_021ab74c, (channelCount << 11) + 0x20, 0x20);
        if (buffer) {
            player->unk7c = buffer;

            buffer = NNS_FndAllocFromExpHeapEx(data_021ab74c, (channelCount << 13) + 0x20, 4);
            if (buffer) {
                player->unk80 = buffer;

                switch (entry->unk7 & 0x20) {
                default:
                    buffer = NNS_FndAllocFromExpHeapEx(data_021ab74c, (channelCount << 10) + 0x20, 4);
                    if (buffer == 0) {
                        break;
                    }
                    player->unk84 = buffer;
                    /* Fall through once the optional buffer is ready. */
                case 0:
                    player->unkb0 = 0xa000;
                    player->unk0 = owner;
                    *owner = player;
                    return 1;
                }
            }
        }
    }
    func_02032130(player);
    return 0;
}
