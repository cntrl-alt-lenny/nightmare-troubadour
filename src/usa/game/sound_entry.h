/* region_sync: this region's own header
 * Load requests hold eight halfword IDs at 0x18 and eight pointers at 0x28.
 * The playing sound has shorter parameters and no EUR ramp at 0x40.
 * Type and member names keep EUR suffixes except for SoundEntry.unk32 and
 * unk34, named for their regional offsets. */
#ifndef GAME_SOUND_ENTRY_H_
#define GAME_SOUND_ENTRY_H_

#include "sound_handle.h"
#include "sound_ramp.h"

struct SoundStreamPlayer;

typedef struct SoundBlock SoundBlock;

typedef struct SoundLoadRequest {
    int unk0;
    int id;           /* 0x04: 0: free */
    unsigned int unk08;
    int unkc;
    SoundBlock *unk10;
    SoundBlock *unk14;
    unsigned short unk18[8];
    SoundBlock *unk38[8];
    unsigned char unk58;
    unsigned char unk59;
    signed char unk5a;
    signed char unk5b;
} SoundLoadRequest;                 /* 0x4c bytes */

typedef struct SoundParams {
    void *unk0;
    unsigned short unk12;
    short unk10;
    unsigned short unk14;
    unsigned short unk16;
    unsigned char unk18, unk19;
    unsigned char unk1e, unk1f;
    unsigned char unk1a;
    signed char unk1b;
    unsigned char unk1c, unk1d;
    unsigned char unk22, unk23, unk24;
    signed char unk20;
} SoundParams;

typedef struct StreamHandle {
    struct SoundStreamPlayer *player;
} StreamHandle;

/* The loop in func_0202ebb0 advances through 24 entries at 0x40 bytes each. */
typedef struct SoundEntry {
    SoundLoadRequest *unk0;
    union {
        SndHandle handle;
        StreamHandle streamHandle;
        struct SoundStreamPlayer *stream;
        void *owner;
    };
    WaveChannel *unk8;
    SoundParams unkc;
    unsigned int id;           /* 0x24 */
    int unk38;
    int options;
    unsigned short unk4c;      /* 0x30 */
    unsigned short unk32, unk34;
    char pad36[2];
    signed char unk4e;         /* 0x38 */
    char pad39;
    signed char unk51, unk52, unk53;
    char pad3d[3];
} SoundEntry;

typedef struct {
    unsigned char unk0, unk1;
    unsigned short unk2, unk4;
    unsigned char unk6, unk7;
} Unk021ab734;

extern SoundEntry data_021aa044[24];
extern SoundEntry *data_021a9e9c[];
extern SoundEntry *data_021a9e7c, *data_021a9e80;
extern Unk021ab734 *data_021a9e84;

#endif
