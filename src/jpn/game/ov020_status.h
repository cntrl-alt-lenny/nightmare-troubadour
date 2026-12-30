#ifndef GAME_OV020_STATUS_H_
#define GAME_OV020_STATUS_H_

/* The card name and its scrolling text, immediately before the status panel. */
typedef struct Ov020CardInfo {
    int name, unk4, unk8, unkC;
    int nameTiles, scrollTicks, firstTile, availableTiles;
} Ov020CardInfo;

extern Ov020CardInfo data_ov020_02280ebc;

/* The status panel ends where the card text starts, 0x64 bytes from its base. */
typedef struct Ov020DuelStatus {
    int enabled, visible, slide, turnPlayer;
    int phase, unk14, playerScale;
    int lifePoints[2];              /* 0x1c */
    int unk24[2], faces[2], faceTicks[2];
    int remaining[2];               /* 0x3c, counted down in steps of at most 100 */
    int change[2];                  /* signed amount drawn over the field */
    int changeTimer, changeMode, unk54, unk58, unk5c, resultBanner;
} Ov020DuelStatus;

extern Ov020DuelStatus data_ov020_02280edc;

typedef struct {
    unsigned int attr;
    unsigned short tile, unk06;
} Ov020StatusSprite;

#endif /* GAME_OV020_STATUS_H_ */
