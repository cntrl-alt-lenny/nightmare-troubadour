/* A playing sound is one SoundEntry. Its data is read from the sound archive into SoundArcBlocks of
 * an expanded heap, gathered per sound in a SoundLoadRequest and read by the load thread. Streams
 * play through eight SoundStreamPlayers. Names come from this game's code; "(guess)" marks what is
 * likely but not shown. Plain C types, because our files define u32 in two ways. */
#ifndef GAME_SOUND_H_
#define GAME_SOUND_H_

typedef struct {
    char unk00[0xc];
} SoundDef;                         /* 0xc bytes */

#include "sound_entry.h"
#include "library_objects.h"

typedef struct {
    unsigned int fileId;
    unsigned short bankNo;
} SoundSeqInfo;

typedef struct {
    unsigned int fileId;
} SoundSeqArcInfo;

typedef struct {
    unsigned int fileId;
    unsigned short waveArcNo[4];    /* 0x04: none */
} SoundBankInfo;

typedef struct {
    unsigned int fileId : 24;
    unsigned int flags : 8;         /* bit 0: the waves are loaded one by one */
} SoundWaveArcInfo;

typedef struct {
    unsigned char type;             /* SOUND_GROUP_... */
    unsigned char unk01[3];
    int number;
} SoundGroupItem;

typedef struct {
    unsigned int count;
    SoundGroupItem items[1];
} SoundGroupInfo;

enum { SOUND_GROUP_SEQ, SOUND_GROUP_BANK, SOUND_GROUP_WAVEARC, SOUND_GROUP_SEQARC };

enum {
    SOUND_BLOCK_TYPE_SEQ,
    SOUND_BLOCK_TYPE_BANK,
    SOUND_BLOCK_TYPE_WAVEARC,
    SOUND_BLOCK_TYPE_SEQARC,
    SOUND_BLOCK_TYPE_SMALL,         /* a stream's header, or a SoundBankWork */
    SOUND_BLOCK_TYPE_WAVE = 6,      /* one wave of an archive */
    SOUND_BLOCK_TYPE_WAVEARC_HEAD = 7   /* a wave archive without its waves */
};

/* The start of a stream file, as read into a block. */
typedef struct {
    char unk00[0x18];
    unsigned char format;
    unsigned char loop;
    unsigned char channelCount;     /* 0x1a */
    unsigned char unk1b;
    unsigned short unk1c;
    unsigned short timer;           /* 0x1e: (guess) */
    int loopStart;                  /* 0x20 */
    int sampleCount;                /* 0x24 */
    int dataOffset;                 /* 0x28: in the file */
    int blockCount;                 /* 0x2c */
    int unk30;
    int blockSamples;               /* 0x34 */
    int unk38, lastBlockSamples;
} SoundStreamHeader;                /* 0x40 bytes */

#include "game/adpcm_state.h"

typedef struct SoundStreamChannel {
    union { AdpcmState adpcm; int packed; };
    unsigned int offset;
    unsigned short filled, unk0a;
} SoundStreamChannel;

/* A place in a stream. A player's state memory starts with two of them. */
typedef struct SoundStreamCursor {
    union { unsigned int pos; int samplePosition; };
    unsigned short blockCount;              /* 0x04 */
    unsigned short filled;          /* 0x06: decoded PCM samples so far */
    SoundStreamChannel channels[2];
} SoundStreamCursor;                /* 0x20 bytes */

typedef struct {
    int key;
    union { AdpcmState adpcm; int packed; };
} AdpcmSlot;

typedef struct {
    SoundStreamCursor cursors[2];
    AdpcmSlot slots[8];
} SoundStreamState;

typedef struct SoundStreamPlayer {
    struct SoundStreamPlayer **owner;
    union {
        SndStrm stream;
        struct {
            char unk04[0x5c];       /* The channel list uses only the start of channelNo. */
            int romBase[2];
            unsigned int pos;       /* 0x68: start in ms, then the archive offset of the file */
            int channelOffset;      /* 0x6c: between the two channels */
            unsigned int end;       /* 0x70: in samples */
        };
    };
    SoundStreamHeader *header;      /* 0x74 */
    union { SoundStreamCursor *cursors; SoundStreamState *state; }; /* 0x78 */
    void *unk7c;
    char *ringBuffer;               /* 0x80: 0x1000 bytes per channel */
    unsigned char (*adpcm)[2][0x200];
    SoundRamp fade, volume, pan;    /* 0x88, 0x94, 0xa0 */
    unsigned short streamNo;
    unsigned char channels[2];
    unsigned short flags;           /* 0xb0: SOUND_STREAM_... */
    unsigned short blockSamples;    /* 0xb2 */
    unsigned short nextAdpcmSlot, unkb6;
    unsigned short channelCount;    /* 0xb8 */
    short unkba;
    unsigned char unkbc, unkbd;
    unsigned char sampleBytes;      /* 0xbe: Sound_ReadStreamPcm */
    unsigned char decodeAdpcm;
    signed char unkc0;
    unsigned char isReady;          /* 0xc1 */
    char unkc2[0x2];
} SoundStreamPlayer;                /* 0xc4 bytes */

SoundBlock *func_02030e04(SoundLoadRequest *request, int bankNo, int waveArcNo, int flags);
void *Sound_LoadArchiveFile(int fileId, int type, int flags);
int Sound_LoadBankWaveArchives(SoundLoadRequest *request, int bankNo, int flags);
int Sound_LoadBank(SoundLoadRequest *request, int bankNo, int flags);
int Sound_LoadSequence(SoundLoadRequest *request, int seqNo, int flags);
int Sound_LoadSequenceArchive(SoundLoadRequest *request, int seqArcNo, int flags);

void func_0203175c(SoundStreamPlayer *player, int target, int frames);
void func_0203176c(SoundStreamPlayer *player, int target, int frames);
void func_0203177c(SoundRamp *ramp, int target, int frames);

void Sound_ResetStreamBlockFill(SoundStreamCursor *cursor);
void Sound_ApplyPendingStreamCursor(SoundStreamPlayer *player, SoundStreamCursor *source);
int Sound_FillStreamBuffer(SoundStreamPlayer *player, void **dest, int index);

#endif /* GAME_SOUND_H_ */
