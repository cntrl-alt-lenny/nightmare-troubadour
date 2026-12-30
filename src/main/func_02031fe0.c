#include "game/sound.h"
#include "game/sound_entry.h"
typedef unsigned char u8;
typedef unsigned short u16;

extern SoundStreamPlayer data_021ad2a4[];
extern void *data_021ab74c;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, unsigned int requested, int align);
extern void func_02032130(SoundStreamPlayer *player);

int func_02031fe0(SoundStreamPlayer **owner, int index, int id, int position) {
    SoundStreamPlayer *player;
    Unk021ab734 *entry;
    int channelCount;
    void *buffer;

    entry = &data_021ab734[id & 0xffff];
    player = &data_021ad2a4[index];

    player->streamNo = entry->unk2;
    player->pos = position;
    player->header = 0;
    player->cursors = 0;
    player->unk7c = 0;
    player->ringBuffer = 0;
    player->adpcm = 0;
    player->channels[0] = player->channels[1] = 0xff;
    channelCount = 1;
    if (entry->unk7 & 0x40) {
        channelCount = 2;
    }

    buffer = NNS_FndAllocFromExpHeapEx(data_021ab74c, 0xa0, 4);
    if (buffer) {
        player->cursors = buffer;

        buffer = NNS_FndAllocFromExpHeapEx(data_021ab74c, (channelCount << 11) + 0x20, 0x20);
        if (buffer) {
            player->unk7c = buffer;

            buffer = NNS_FndAllocFromExpHeapEx(data_021ab74c, (channelCount << 13) + 0x20, 4);
            if (buffer) {
                player->ringBuffer = buffer;

                switch (entry->unk7 & 0x20) {
                default:
                    buffer = NNS_FndAllocFromExpHeapEx(data_021ab74c, (channelCount << 10) + 0x20, 4);
                    if (buffer == 0) {
                        break;
                    }
                    player->adpcm = buffer;
                    /* Fall through once the optional buffer is ready. */
                case 0:
                    player->flags = 0xa000;
                    player->owner = owner;
                    *owner = player;
                    return 1;
                }
            }
        }
    }
    func_02032130(player);
    return 0;
}
