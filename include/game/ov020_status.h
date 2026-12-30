#ifndef GAME_OV020_STATUS_H_
#define GAME_OV020_STATUS_H_

/* Same 0x6c bytes as Ov020DuelStatus. The portrait and phase loaders include
 * a different definition of u32, so this view uses only built-in types. */
typedef struct Ov020StatusPanel {
    int enabled, visible, slide, turnPlayer;
    int phase, unk14, tick, playerScale, unk20;
    int lifePoints[2];          /* 0x24 */
    int unk2c[2], unk34[2], unk3c[2];
    int remaining[2];           /* 0x44, counted towards zero in steps of at most 100 */
    int change[2];              /* signed amount drawn over the field */
    int changeTimer, changeMode, unk5c;
    int unk60, unk64, resultBanner;
} Ov020StatusPanel;

typedef struct {
    unsigned int attr;
    unsigned short tile, unk06;
} Ov020StatusSprite;

#endif /* GAME_OV020_STATUS_H_ */
