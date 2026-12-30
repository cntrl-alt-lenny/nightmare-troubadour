#ifndef GAME_SOUND_RAMP_H_
#define GAME_SOUND_RAMP_H_

typedef struct SoundRamp {
    int current;                    /* 8 fraction bits */
    int target;
    short step;
    short frames;                   /* left */
} SoundRamp;                        /* 0xc bytes */

typedef struct {
    int unk0;
    int unk4;
    short unk8;
    unsigned short unka;
    int unkc;
} CategoryVolume;

typedef struct {
    unsigned short unk0;
    char pad2[0xe];
} CategoryScale;

#endif
