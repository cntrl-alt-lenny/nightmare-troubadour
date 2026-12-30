#ifndef GAME_SAVE_H_
#define GAME_SAVE_H_

#include "game/types.h"

/* Scene_Push saves the caller. Scene_RecordCurrent saves the current scene at the next
 * free position without increasing the depth. */
typedef struct {
    int mode, result, choice, unk0c;
} SavedScene;
typedef struct {
    SavedScene scenes[8];
    int depth;
} SceneStack;

typedef union {
    u8 bytes[0x1b0c];
    struct {
        u32 unk00;
        /* duelLayout: bit 0 the phase bar at the right edge; bit 1 field and phase bar 16 pixels
         * higher, the card name at the bottom */
        union {
            struct { u32 language : 3, : 2, : 27; };
            struct { u32 : 3, unk4_3 : 1, unk4_4 : 1, : 27; };
        };
        char unk08[0x540];
        SceneStack sceneStack;      /* 0x548 */
        u8 nameLanguage : 3, unk5cc_3 : 3, : 2;       /* 0x5cc */
        char unk5cd[0x15];
        u16 unk5e2;
        u32 unk5e4;
        u16 unk5e8;
        u16 unk5ea;
        u32 unk5ec;
        u32 unk5f0;
        u32 unk5f4;
        u32 clothesAndDisks;
        u32 titles[2];              /* 0x5fc */
        union {
            u32 : 16;
            u32 unk604;
        };
        int unk608;
        u32 : 10, : 10, : 8, : 4;
        char unk610[0x1998];
    };
} Save;
extern Save gSave;

#endif /* GAME_SAVE_H_ */
