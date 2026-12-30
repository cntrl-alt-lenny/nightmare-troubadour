/* A playing sound is one SoundEntry. Its data is read from the sound archive into SoundArcBlocks of
 * an expanded heap, gathered per sound in a SoundLoadRequest and read by the load thread. Streams
 * play through eight SoundStreamPlayers. Names come from this game's code; "(guess)" marks what is
 * likely but not shown. Plain C types, because our files define u32 in two ways. */
#ifndef GAME_SOUND_H_
#define GAME_SOUND_H_

#include "sound_ramp.h"

#include "sound_entry.h"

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

/* Head of a block of the sound heap; the data follows. */
typedef struct SoundArcBlock {
    char unk00[0x1e];
    unsigned char type;             /* 0x1e: SOUND_BLOCK_TYPE_... */
    unsigned char unk1f;
} SoundArcBlock;                    /* 0x20 bytes */

enum {
    SOUND_BLOCK_TYPE_SEQ,
    SOUND_BLOCK_TYPE_BANK,
    SOUND_BLOCK_TYPE_WAVEARC,
    SOUND_BLOCK_TYPE_SEQARC,
    SOUND_BLOCK_TYPE_SMALL,         /* a stream's header, or a SoundBankWork */
    SOUND_BLOCK_TYPE_WAVE = 6,      /* one wave of an archive */
    SOUND_BLOCK_TYPE_WAVEARC_HEAD = 7   /* a wave archive without its waves */
};

/* The block that lists the single waves a bank needs. */
typedef struct SoundBankWork {
    char unk00[0x28];
    unsigned short bankNo;          /* 0x28 */
    unsigned short unk2a;
    unsigned short waveArcNo;       /* 0x2c */
    char unk2e[0xa];
} SoundBankWork;

typedef struct SoundReadSlot {
    char unk00[0xc];
} SoundReadSlot;                    /* 0xc bytes */

/* The start of a stream file, as read into a block. */
typedef struct {
    char unk00[0x40];
} SoundStreamHeader;                /* 0x40 bytes */

#include "game/adpcm_state.h"

typedef struct SoundStreamChannel {
    char unk00[0xc];
} SoundStreamChannel;

/* A place in a stream. A player's state memory starts with two of them. */
typedef struct SoundStreamCursor {
    char unk00[0x20];
} SoundStreamCursor;                /* 0x20 bytes */

typedef struct SoundAdpcmSlot {
    char unk00[0x8];
} SoundAdpcmSlot;

typedef struct SoundStreamData {
    char unk00[0xc0];
} SoundStreamData;

typedef struct SoundStreamPlayer {
    char unk00[0x78];
    SoundStreamCursor *cursors;     /* 0x78: 0xe0 bytes of state */
    char unk7c[0x43];
    unsigned char decodeAdpcm;
    char unkc0[0x4];
} SoundStreamPlayer;                /* 0xc4 bytes */

void *func_02030e04(SoundLoadRequest *request, int bankNo, int waveArcNo, int flags);
void *Sound_LoadArchiveFile(int fileId, int type, int flags);
int Sound_LoadBankWaveArchives(SoundLoadRequest *request, int bankNo, int flags);
int Sound_LoadBank(SoundLoadRequest *request, int bankNo, int flags);
int Sound_LoadSequence(SoundLoadRequest *request, int seqNo, int flags);
int Sound_LoadSequenceArchive(SoundLoadRequest *request, int seqArcNo, int flags);

void Sound_ResetStreamBlockFill(SoundStreamCursor *cursor);
void Sound_ApplyPendingStreamCursor(SoundStreamPlayer *player, SoundStreamCursor *source);
int Sound_FillStreamBuffer(SoundStreamPlayer *player, void **dest, int index);

#endif /* GAME_SOUND_H_ */
