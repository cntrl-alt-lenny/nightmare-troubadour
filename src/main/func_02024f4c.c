typedef unsigned char u8;
typedef unsigned short u16;

typedef struct CellAnimation CellAnimation;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    char pad0[8];
    CellAnimation *cellAnimations[32];
    void *loaded[2];
    u16 paused[32];
    u16 playbackFlags[32];
    int mask;
} ScriptCellSet;

typedef struct {
    short slot;
    u8 unk2;
    u8 flags;
} ScriptMotion;

typedef struct {
    char pad0[0x94];
    ScriptCellSet set;
    char pad1a8[0x18];
    ScriptMotion motion;
    char pad1c4[6];
    u16 active : 1;
    u16 unk1ca_1 : 15;
} ScriptSprite;

extern HeapInfo data_02096f64;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern void func_02006d70(void *arg0);
extern int Script_FreeMotionSlot(int slot);

int func_02024f4c(ScriptSprite *sprite) {
    ScriptCellSet *set = &sprite->set;
    u8 *motionFlags;
    int i;

    for (i = 0; i < 32; i++) {
        if (set->cellAnimations[i] != 0) {
            CellAnimation *cell = set->cellAnimations[i];

            func_02007320(cell);
            NNS_FndFreeToExpHeap(data_02096f64.unk2c, cell);
            set->cellAnimations[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (set->loaded[i] != 0) {
            func_02006d70(set->loaded[i]);
            set->loaded[i] = 0;
        }
    }
    motionFlags = &sprite->motion.flags;
    if (sprite->motion.slot >= 0) {
        Script_FreeMotionSlot(sprite->motion.slot);
        sprite->motion.slot = -1;
        *motionFlags &= ~1;
    }
    sprite->active = 0;
    return 1;
}
