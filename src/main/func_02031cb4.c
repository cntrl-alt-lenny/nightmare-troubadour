#include "game/memory_clear.h"
#include "game/library_objects.h"

typedef struct {
    int unk0;
    int unk4;
    unsigned short unk8;
    unsigned short unka;
} CursorChannel;

typedef struct {
    int unk0;
    unsigned short unk4;
    unsigned short unk6;
    CursorChannel unk8[2];
} StreamCursor;

typedef struct {
    int unk0;
    char pad4[3];
    unsigned char unk7;
} StreamSlot;

typedef struct {
    StreamCursor unk0[2];
    StreamSlot unk40[8];
} StreamCursors;

typedef struct {
    char pad0[0x18];
    unsigned char unk18;
    char pad19;
    unsigned char unk1a;
    char pad1b;
    unsigned short unk1c;
    unsigned short unk1e;
    char pad20[4];
    int unk24;
    char pad28[4];
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
} StreamHeader;

typedef struct {
    char pad0[0x10];
    unsigned int unk10;
    char pad14[0xc];
} Unk0202fa88;

typedef struct {
    unsigned int unk0;
    unsigned char unk4;
} StreamInfo;

typedef struct {
    int unk0;
    int unk4;
    unsigned short unk8;
    unsigned short unka;
} StreamFade;

typedef struct {
    char pad0[0x64];
} SndStrmView;

typedef struct {
    char pad0[4];
    SndStrmView unk4;
    unsigned int unk68;
    int unk6c;
    int unk70;
    StreamHeader *unk74;
    StreamCursors *unk78;
    void *unk7c;
    char pad80[8];
    StreamFade unk88;
    StreamFade unk94;
    StreamFade unka0;
    unsigned short unkac;
    unsigned char unkae[2];
    unsigned short unkb0;
    unsigned short unkb2;
    unsigned short unkb4;
    unsigned short unkb6;
    unsigned short unkb8;
    unsigned short unkba;
    char padbc;
    unsigned char unkbd;
    unsigned char unkbe;
    unsigned char unkbf;
    unsigned char unkc0;
} StreamPlayer;

typedef void (*SndStrmCallbackView)(int status, int channelCount, void **buffer, int length, int format, void *arg);

extern void *NNS_SndArcGetStrmInfo(int idx);
extern Unk0202fa88 *func_0202fa88(unsigned int id);
extern int Mod(int a, int b);
extern unsigned int NNS_SndArcGetFileOffset(unsigned int file);
extern int func_020321c8(StreamPlayer *player);
extern int NNS_SndStrmSetup(SndStrmView *stream, int format, void *waveBuffer, int totalBytes, int ticksPerSample, int blocksPerBuffer, SndStrmCallbackView callback, void *arg);
extern void OS_HaltForever(void);
extern void NNS_SndStrmSetChannelPan(SndStrm *stream, int channel, int pan);
extern int NNS_SndStrmStart(SndStrm *strm);
extern void func_0203176c(StreamPlayer *player, int volume, int frames);
extern void func_020322ac(int status, int channelCount, void **buffer, int length, int format, void *arg);

int func_02031cb4(StreamPlayer *player) {
    unsigned int sample;
    int i;
    int j;
    int start;
    StreamCursor *cursors;
    StreamInfo *info;
    Unk0202fa88 *block;
    int format;
    StreamFade *volume;
    StreamFade *fade;
    StreamFade *pan;
    StreamHeader *header;
    int count;
    int samples;

    info = NNS_SndArcGetStrmInfo(player->unkac);
    block = func_0202fa88(info->unk0);
    if (block == 0) {
        return 0;
    }
    player->unk74 = (StreamHeader *)(block + 1);
    sample = player->unk74->unk1c * player->unk68 / 1000;
    cursors = player->unk78->unk0;
    start = Mod(sample, 0x3f8);
    start = sample - start;
    for (i = 0; i < 2; i++, cursors++) {
        cursors->unk0 = start;
        cursors->unk4 = 0;
        cursors->unk6 = 0;
        for (j = 0; j < 2; j++) {
            cursors->unk8[j].unk4 = start;
            cursors->unk8[j].unk8 = 0;
            cursors->unk8[j].unka = 0xffff;
        }
    }
    player->unk78->unk0[0].unk4 = 4;
    fade = &player->unk88;
    fade->unk0 = fade->unk4 = 0x7f00;
    fade->unka = 0;
    volume = &player->unk94;
    volume->unk0 = 0;
    volume->unk4 = 0x7f00;
    volume->unka = 0;
    pan = &player->unka0;
    pan->unk0 = pan->unk4 = 0x4000;
    pan->unka = 0;
    for (i = 0; i < 8; i++) {
        player->unk78->unk40[i].unk0 = 0;
        player->unk78->unk40[i].unk7 = 0xff;
    }
    player->unkc0 = 0;
    player->unkb4 = 0;
    player->unk68 = NNS_SndArcGetFileOffset(info->unk0);
    player->unkbd = info->unk4;
    player->unkb8 = player->unk74->unk1a;
    player->unkba = 0;
    player->unkbf = 0;
    player->unkbe = 2;
    player->unkb6 = 0x100;
    switch (player->unk74->unk18) {
    case 0:
        player->unkb6 = 0x200;
        format = 0;
        player->unkbe = 1;
        player->unkb2 = 0x200;
        player->unk6c = player->unk74->unk38;
        player->unk70 = player->unk74->unk24;
        break;
    case 1:
        player->unkb2 = 0x100;
        format = 1;
        player->unk6c = player->unk74->unk38;
        player->unk70 = player->unk74->unk24;
        break;
    case 2:
        format = 1;
        player->unkbf = 1;
        player->unkb2 = player->unk74->unk34;
        player->unk6c = player->unk74->unk30;
        header = player->unk74;
        count = header->unk2c;
        samples = header->unk34 * (count - 1);
        player->unk70 = samples + header->unk3c;
        break;
    }
    if (func_020321c8(player) == 0) {
        return 0;
    }
    MI_CpuClearFast(player->unk7c, player->unkb8 << 11);
    if (NNS_SndStrmSetup(&player->unk4, format, player->unk7c, player->unkb8 << 11, player->unk74->unk1e, 4,
                         func_020322ac, player) == 0) {
        OS_HaltForever();
    }
    NNS_SndStrmSetChannelPan((SndStrm *)&player->unk4, 0, 0x40);
    if (player->unk74->unk1a == 2) {
        NNS_SndStrmSetChannelPan((SndStrm *)&player->unk4, 0, 0);
        NNS_SndStrmSetChannelPan((SndStrm *)&player->unk4, 1, 0x7f);
    }
    player->unkb0 &= ~0x2000;
    NNS_SndStrmStart((SndStrm *)&player->unk4);
    func_0203176c(player, 0x7f, 0);
    return 1;
}
