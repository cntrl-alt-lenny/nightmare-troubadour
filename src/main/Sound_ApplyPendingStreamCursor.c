typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    short unk0;
    u8 unk2;
    u8 unk3;
    u32 unk4;
    u16 unk8;
    u16 unka;
} SoundStreamChannel;

typedef struct SoundStreamCursor {
    u32 unk0;
    short unk4;
    u16 unk6;
    SoundStreamChannel channels[2];
} SoundStreamCursor;

typedef struct {
    char pad0[0x78];
    SoundStreamCursor *cursors;
    char pad7c[8];
    u8 (*adpcm)[2][0x200];
    char pad88[0x28];
    u16 flags;
    char padb2[6];
    u16 channelCount;
    char padba[5];
    u8 decodeAdpcm;
} SoundStreamPlayer;

extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void Sound_ResetStreamBlockFill(SoundStreamCursor *cursor);

void Sound_ApplyPendingStreamCursor(SoundStreamPlayer *player, SoundStreamCursor *source) {
    SoundStreamCursor *dest;
    u32 i;

    if (!(player->flags & 0x10)) {
        return;
    }
    dest = player->cursors;
    if (source != dest + 1) {
        return;
    }
    if (player->decodeAdpcm) {
        i = 0;
        do {
            if (dest->channels[i].unka != source->channels[i].unka) {
                dest->channels[i].unka = source->channels[i].unka;
                MIi_CpuCopyFast(player->adpcm[i][1], player->adpcm[i][0], 0x200);
            }
            i++;
        } while (i < player->channelCount);
    }
    *dest = *source;
    Sound_ResetStreamBlockFill(dest);
    dest->channels[0].unk3 = dest->channels[1].unk3 = 0xff;
    player->flags &= ~0x10;
}
