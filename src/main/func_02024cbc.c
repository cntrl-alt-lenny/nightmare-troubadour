typedef unsigned char u8;
typedef unsigned short u16;

typedef struct CellAnimation CellAnimation;

typedef struct {
    char pad0[0x11];
    u8 animationCount;
    char pad12[0x1a];
} ScriptCellData;

typedef struct {
    char pad0[8];
    CellAnimation *cellAnimations[32];
    char pad88[8];
    u16 paused[32];
    u16 playbackFlags[32];
    int mask;
} ScriptCellSet;

typedef struct {
    char pad0[0x68];
    ScriptCellData data;
    ScriptCellSet set;
} ScriptSprite;

extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void CellAnimation_SetActive(CellAnimation *sprite, int active);

int func_02024cbc(ScriptSprite *sprite, int paused, int playbackFlags, int index, int frame) {
    CellAnimation *cell;
    ScriptCellData *data = &sprite->data;
    ScriptCellSet *set = &sprite->set;
    int i;

    if (index < 0) {
        for (i = 0; i < data->animationCount; i++) {
            cell = set->cellAnimations[i];
            CellAnimation_SetFrame(cell, frame);
            CellAnimation_SetActive(cell, 1);
            set->paused[i] = paused;
            set->playbackFlags[i] = playbackFlags;
        }
    } else {
        cell = set->cellAnimations[index];
        CellAnimation_SetFrame(cell, frame);
        CellAnimation_SetActive(cell, 1);
        set->paused[index] = paused;
        set->playbackFlags[index] = playbackFlags;
    }
    return 1;
}
