#ifndef GAME_SHARED_SCENE_H_
#define GAME_SHARED_SCENE_H_

#include "game/types.h"
#include "game/keys.h"
#include "game/deck_cards.h"

/* A step of a scene runs once a frame and returns 1 when it is finished. */
typedef int (*SceneStep)(void);

typedef struct {
    SceneStep scene;
    void (*vblank)(void);
    void (*wirelessCallback)(void);
    void (*soundCallback)(void);
    int (*poll)(void);
    u32 interruptFlags;
    int resetEnabled;
    int finishLoads;                /* drain the queues before the next frame */
    int vramMovesPending;           /* textures or palettes */
    int vblanks;
    int extraFrames;                /* 0x28: to catch up after a slow frame */
    int frame;                      /* 0x2c: counts all the time */
    int result;                     /* of a scene: what the next one has to know */
    int choice;                     /* 0x34: more of the same */
    int unk038;                     /* saved with result and choice by Scene_Push */
    int goalDuelist;                /* 0x3c: the map takes the player there */
    union { char pad040[0xac0]; int version, creditsByPassword, searchPlace; };
    union { Keys keys; char padb00[0x4c]; }; /* 0xb00 */
    int mode;
    int unkb50;
    int step;                       /* 0xb54: of the scene that runs */
    union { int part; u32 menuRow; };      /* part of a step, or the duel selection row */
    union { int unkb5c, menuDrawn; };
    union { int unkb60; u32 menuDigit; };
    int music, lastMusic;           /* 0xb64 */
    u32 fieldBackground;
    union { int duelType; u32 menuDuelType; };                   /* 0xb70: 0 a single duel, 1 a match */
    union { int puzzle; u32 menuPuzzle; };                     /* 0xb74: the duel puzzle that was started last */
    u32 gameNumber;                 /* 0xb78: in a match, from 0 */
    int gamesWon[2];                /* 0xb7c: in a match, by place in tables of two */
    int duelResult;                 /* 0xb84: 0 before a duel ends; with 1 a puzzle is solved */
    int duelStep;
    int opponentLevel;              /* 0xb8c */
    union {
        int unkb90[2];
        struct { u32 opponentLooks; int opponentFriend; };
        struct { int timedDuel, timeLimit; };
        int opponentSummonedUriaHamonOrRaviel;
    };
    int duelists[2];               /* same pair in the wireless scenes */
    int deckIds[2];
    s8 nameLanguages[2];            /* 0xba8: the two players, for a duel */
    char names[2][24];
    s8 deckNameLanguages[2];        /* 0xbda */
    char deckNames[2][24];
    u32 random;                     /* 0xc0c: the same on both consoles */
    int player;                     /* 0xc10: 0 or 1, the place of this player in tables of two */
    int controls[2];                /* 0xc14: 0 this player, 1 the computer, 2 another console */
    int firstPlayer;                /* 0xc1c: who begins the duel */
    union {
        DeckCards decks[2];         /* 0xc20: one per player in a duel */
        struct {
            char padc20[0xe8];
            int newCards;
        };
    };
    int gameResult;             /* 0xdf0: of one game: 1 won, 2 lost, 3 drawn */
    union {
        char pade60[8];
        struct {
            char pade60Menu[4];
            unsigned paletteSwap : 1, aging : 1, : 30; /* aging also drives duel dialogue */
        };
    };
    union {
        struct { int unkdfc, unke00; };
        struct { u16 wifiExperience, experience, points, pade6e; };
    };
} SharedState;                      /* 0xe04 bytes */
extern SharedState gSharedState;

#endif /* GAME_SHARED_SCENE_H_ */
