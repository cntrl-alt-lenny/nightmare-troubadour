#ifndef GAME_CARD_TABLES_H_
#define GAME_CARD_TABLES_H_

typedef struct {
    short tiers[3][10];
} PresentCardEntry;

typedef struct {
    int values[20];
} PageFrames;

typedef struct {
    PageFrames frames;
    const char *types[21];
} FramesAndTypes;

typedef struct {
    unsigned short id, fieldKind;
} FieldSpellKind;

#endif
