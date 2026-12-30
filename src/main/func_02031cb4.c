#include "game/memory_clear.h"
#include "game/sound.h"
#include "game/sound_capture.h"

typedef struct {
    char pad0[0x10];
    unsigned int unk10;
    char pad14[0xc];
} Unk0202fa88;

typedef struct {
    unsigned int unk0;
    unsigned char unk4;
} StreamInfo;

extern void *NNS_SndArcGetStrmInfo(int idx);
extern Unk0202fa88 *func_0202fa88(unsigned int id);
extern int Mod(int a, int b);
extern unsigned int NNS_SndArcGetFileOffset(unsigned int file);
extern int func_020321c8(SoundStreamPlayer *player);
extern void OS_HaltForever(void);
extern void func_020322ac(int status, int channelCount, void **buffer, unsigned int length, int format, void *arg);

int func_02031cb4(SoundStreamPlayer *player) {
    unsigned int sample;
    int i;
    int j;
    unsigned int start;
    SoundStreamCursor *cursors;
    StreamInfo *info;
    Unk0202fa88 *block;
    int format;
    SoundRamp *volume;
    SoundRamp *fade;
    SoundRamp *pan;
    SoundStreamHeader *header;
    int count;
    int samples;

    info = NNS_SndArcGetStrmInfo(player->streamNo);
    block = func_0202fa88(info->unk0);
    if (block == 0) {
        return 0;
    }
    player->header = (SoundStreamHeader *)(block + 1);
    sample = player->header->unk1c * player->pos / 1000;
    cursors = player->cursors;
    start = Mod(sample, 0x3f8);
    start = sample - start;
    for (i = 0; i < 2; i++, cursors++) {
        cursors->pos = start;
        cursors->blockCount = 0;
        cursors->filled = 0;
        for (j = 0; j < 2; j++) {
            cursors->channels[j].offset = start;
            cursors->channels[j].filled = 0;
            cursors->channels[j].unk0a = 0xffff;
        }
    }
    player->cursors[0].blockCount = 4;
    fade = &player->fade;
    fade->current = fade->target = 0x7f00;
    fade->frames = 0;
    volume = &player->volume;
    volume->current = 0;
    volume->target = 0x7f00;
    volume->frames = 0;
    pan = &player->pan;
    pan->current = pan->target = 0x4000;
    pan->frames = 0;
    for (i = 0; i < 8; i++) {
        player->state->slots[i].unk0 = 0;
        player->state->slots[i].unk7 = 0xff;
    }
    player->unkc0 = 0;
    player->unkb4 = 0;
    player->pos = NNS_SndArcGetFileOffset(info->unk0);
    player->unkbd = info->unk4;
    player->channelCount = player->header->channelCount;
    player->unkba = 0;
    player->decodeAdpcm = 0;
    player->sampleBytes = 2;
    player->unkb6 = 0x100;
    switch (player->header->format) {
    case 0:
        player->unkb6 = 0x200;
        format = 0;
        player->sampleBytes = 1;
        player->blockSamples = 0x200;
        player->channelOffset = player->header->unk38;
        player->end = player->header->sampleCount;
        break;
    case 1:
        player->blockSamples = 0x100;
        format = 1;
        player->channelOffset = player->header->unk38;
        player->end = player->header->sampleCount;
        break;
    case 2:
        format = 1;
        player->decodeAdpcm = 1;
        player->blockSamples = player->header->blockSamples;
        player->channelOffset = player->header->unk30;
        header = player->header;
        count = header->blockCount;
        samples = header->blockSamples * (count - 1);
        player->end = samples + header->unk3c;
        break;
    }
    if (func_020321c8(player) == 0) {
        return 0;
    }
    MI_CpuClearFast(player->unk7c, player->channelCount << 11);
    if (NNS_SndStrmSetup(&player->stream, format, (int)player->unk7c, player->channelCount << 11, player->header->timer, 4,
                         func_020322ac, player) == 0) {
        OS_HaltForever();
    }
    NNS_SndStrmSetChannelPan(&player->stream, 0, 0x40);
    if (player->header->channelCount == 2) {
        NNS_SndStrmSetChannelPan(&player->stream, 0, 0);
        NNS_SndStrmSetChannelPan(&player->stream, 1, 0x7f);
    }
    player->flags &= ~0x2000;
    NNS_SndStrmStart(&player->stream);
    func_0203176c(player, 0x7f, 0);
    return 1;
}
