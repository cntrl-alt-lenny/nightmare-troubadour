#ifndef GAME_SOUND_RAMP_H_
#define GAME_SOUND_RAMP_H_

typedef struct SoundRamp {
    int current;                    /* 8 fraction bits */
    int target;
    short step;
    short frames;                   /* left */
} SoundRamp;                        /* 0xc bytes */

typedef struct {
    char unk00[0x10];
} CategoryVolume;

typedef struct {
    char unk00[0x10];
} CategoryScale;

#endif
