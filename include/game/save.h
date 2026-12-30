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
    u8 bytes[0xc94];
    struct {
        u32 unk00;
        union {
            struct { u32 language : 3, : 2, : 27; };
            struct { u32 : 3, unk4_3 : 1, unk4_4 : 1, : 27; };
        };
        char unk08[0x4b0];
        int unk4b8;
        char unk4bc[0x8c];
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
        /* The old spellings remain for overlays built separately during migration. */
        union { u32 experienceTowardsNextLevel; u32 clothesAndDisks; }; /* 0x5f8 */
        union {
            struct { u32 points, unk600; }; /* 0x5fc */
            u32 titles[2];
        };
        union {
            u32 : 16;
            u32 unk604;
        };
        int unk608;
        u32 : 10, : 10, : 8, : 4;
        char unk610[8];
        int unk618;
        char unk61c[0xe4];
        int unk700;
        char unk704[0x500];
        u32 unkc04[20];
        u32 unkc54;
        int unkc58;
        char unkc5c[4];
        u32 unkc60;
        u32 unkc64[8];
        u32 unkc84[2];
        u32 unkc8c[2];
    };
} Save;                             /* 0xc94 bytes on the card */
extern Save gSave;

/* The first 12 bytes of the backup, before the size and checksum. */
typedef struct {
    char unk0[8];
    u16 unk8 : 8;
    u16 unk9 : 1;
    u8 padA[2];
} Unk02096f9c;
extern Unk02096f9c data_02096f9c;

#endif /* GAME_SAVE_H_ */
