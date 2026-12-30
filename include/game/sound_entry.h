#ifndef GAME_SOUND_ENTRY_H_
#define GAME_SOUND_ENTRY_H_

#include "game/sound_handle.h"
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
    unsigned int unk18[8];
    SoundBlock *unk38[8];
    unsigned char unk58;
    unsigned char unk59;
    signed char unk5a;
    signed char unk5b;
} SoundLoadRequest;                 /* 0x5c bytes */

typedef struct SoundParams {
    void *unk0;
    SoundRamp unk4;
    short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    signed char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    signed char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    char pad25[3];
} SoundParams;

typedef struct StreamHandle {
    struct SoundStreamPlayer *player;
} StreamHandle;

/* The loop in func_0202efdc advances through 26 entries at 0x58 bytes each. */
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
    unsigned int id;           /* 0x34 */
    int unk38;
    int options;
    SoundRamp unk40;
    unsigned short unk4c;
    signed char unk4e;
    char pad4f;
    signed char unk50, unk51, unk52, unk53;
    char unk54;
    char pad55[3];
} SoundEntry;

typedef struct {
    unsigned char unk0, unk1;
    unsigned short unk2, unk4;
    unsigned char unk6, unk7;
} Unk021ab734;

extern SoundEntry data_021ab8f4[26];
extern SoundEntry *data_021ab760[];
extern SoundEntry *data_021ab73c, *data_021ab740;
extern Unk021ab734 *data_021ab734;

#endif
