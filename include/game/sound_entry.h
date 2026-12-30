#ifndef GAME_SOUND_ENTRY_H_
#define GAME_SOUND_ENTRY_H_

struct SoundStreamPlayer;

typedef struct SoundLoadRequest {
    char unk00[0x5c];
} SoundLoadRequest;                 /* 0x5c bytes */

typedef struct SoundEntry SoundEntry;
struct SoundEntry {
    char unk00[0x78];
};                                          /* 0x78 bytes */

#endif
