/* region_sync: this region's own header
 * Each of the three categories has one scale and volume record.
 * The second label points to current, two bytes into the first record. */
#ifndef GAME_SOUND_RAMP_H_
#define GAME_SOUND_RAMP_H_

typedef struct SoundRamp {
    int current;                    /* 8 fraction bits */
    int target;
    short step;
    short frames;                   /* left */
} SoundRamp;                        /* 0xc bytes */

typedef struct {
    short scale;
    short current;
    short target;
    short step;                     /* 8 fraction bits */
    short offsetFromTarget;         /* 8 fraction bits */
} CategoryVolume;                   /* 0xa bytes */

#endif
