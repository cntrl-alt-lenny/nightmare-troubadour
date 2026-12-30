#ifndef GAME_SOUND_ENTRY_H_
#define GAME_SOUND_ENTRY_H_

#include "game/sound_handle.h"
#include "sound_ramp.h"

struct SoundStreamPlayer;

typedef struct SoundLoadRequest {
    int unk0;
    int id;           /* 0x04: 0: free */
    unsigned int unk08;
    int unkc;
    char unk10[0x4c];
} SoundLoadRequest;                 /* 0x5c bytes */

typedef struct { int x, y; } SoundPosition;
typedef struct SoundEntry SoundEntry;
struct SoundEntry {
    SoundLoadRequest *unk00;
    union { struct SoundStreamPlayer *stream; SndHandle handle; };
    WaveChannel *unk8;
    char unk0c[0xe];
    unsigned short speed;                   /* 0x1a (guess) */
    char unk1c[0xb];
    signed char unk27;
    char unk28[4];
    unsigned char unk2c;
    char unk2d[0x3];
    unsigned char unk30[4];
    unsigned int id;                        /* 0x34 */
    int unk38;
    int options;                            /* 0x3c: the flags it was started with */
    SoundRamp unk40;
    union {
        struct { int x, y; };
        unsigned short unk4c;
        SoundPosition position;         /* 0x4c */
    };
    char unk54[0x6];
    unsigned short unk5a;
    char unk5c[0x1c];
};                                          /* 0x78 bytes */

#endif
