#ifndef GAME_SOUND_ENTRY_H_
#define GAME_SOUND_ENTRY_H_

#include "sound_handle.h"
#include "sound_ramp.h"

struct SoundArcBlock;
struct SoundBankWork;
struct SoundStreamPlayer;

typedef struct SoundLoadRequest {
    char unk00[0x5c];
} SoundLoadRequest;                 /* 0x5c bytes */

typedef struct { int unk00, unk04;} SoundPosition;
typedef struct SoundEntry SoundEntry;
struct SoundEntry {
    char unk00[0x78];
};                                          /* 0x78 bytes */

#endif
