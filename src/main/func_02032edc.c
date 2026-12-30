typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    char pad0[0x70];
} SndStrm;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} SoundRamp;

typedef struct {
    u8 pad0[0x1a];
    u8 unk1a;
} SoundStreamHeader;

typedef struct StreamPlayer {
    int unk0;
    SndStrm unk4;
    SoundStreamHeader *unk74;
    u8 pad78[0x10];
    SoundRamp unk88;
    SoundRamp unk94;
    SoundRamp unka0;
    u8 padac[4];
    u16 unkb0;
    u8 padb2[0xb];
    u8 unkbd;
    u8 padbe[6];
} StreamPlayer;

extern StreamPlayer data_021ad2a4[];
extern short data_02067604[];

extern void func_02031830(StreamPlayer *player, int fadeFrames);
extern int Sound_StepLinearRamp(SoundRamp *a);
extern void func_0204003c(SndStrm *strm, int volume);
extern void NNS_SndStrmSetChannelPan(SndStrm *stream, int channel, int pan);

void func_02032edc(void) {
    int i;
    int value;
    StreamPlayer *player = data_021ad2a4;
    int changed;

    for (i = 0; i < 8; i++, player++) {
        if (!(player->unkb0 & 0x8000)) {
            continue;
        }
        if (player->unkb0 & 1) {
            func_02031830(player, 0);
            continue;
        }
        if ((player->unkb0 & 0x2000) || !(player->unkb0 & 0x4000)) {
            continue;
        }
        changed = 0;
        if (Sound_StepLinearRamp(&player->unk88)) {
            if ((player->unkb0 & 0x1000) && player->unk88.unk0 == 0) {
                func_02031830(player, 0);
                continue;
            }
            changed = 1;
        }
        if (Sound_StepLinearRamp(&player->unk94)) {
            changed = 1;
        }
        if (changed) {
            func_0204003c(&player->unk4, data_02067604[player->unkbd] +
                                             (data_02067604[player->unk88.unk0 >> 8] +
                                              data_02067604[player->unk94.unk0 >> 8]));
        }
        if (Sound_StepLinearRamp(&player->unka0)) {
            value = player->unka0.unk0 >> 8;
            if (player->unk74->unk1a == 2) {
                if (value >= 64) {
                    value = (value - 64) << 1;
                    NNS_SndStrmSetChannelPan(&player->unk4, 0, value);
                    NNS_SndStrmSetChannelPan(&player->unk4, 1, 127);
                } else {
                    NNS_SndStrmSetChannelPan(&player->unk4, 0, 0);
                    NNS_SndStrmSetChannelPan(&player->unk4, 1, value << 1);
                }
            } else {
                NNS_SndStrmSetChannelPan(&player->unk4, 0, value);
            }
        }
    }
}
