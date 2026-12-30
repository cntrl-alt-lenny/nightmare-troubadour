#ifndef GAME_OV002_SHARED_H_
#define GAME_OV002_SHARED_H_

#include "../game/ov000_shared.h"

/* The one file in the table at data_ov002_02275dd4 is satellite.LZnsbmd.
 * Its MDL0 dictionary contains one model. The loader saves that count in unka0_4. */
typedef struct {
    G3dRenderObj unk0[1];
    G3dModel *unk54[1];
    Ov000Unk *unk58[2];
    G3dResFile *unk60[3];
    char pad6c[0x14];
    struct AnimationBank *unk80[1];
    CellBank *unk84[1];
    CellAnimation *unk88[1];
    void *unk8c[1];
    char pad90[0x10];
    u32 unka0_0 : 4;
    u32 unka0_4 : 8;
    u32 unka0_12 : 8;
    u32 unka0_20 : 12;
    u8 unka4;
} Ov002_02261ca4;

extern Ov002_02261ca4 data_ov002_02278cc4;

typedef struct {
    const char *unk0[1];
    const char *unk4[1];
    const char *unk8[1];
    char padc[4];
    int unk10[3];
    int unk1c[6];
    void (*unk34)(unsigned short *);
} Struct_ov002_0225edb4;
extern Struct_ov002_0225edb4 data_ov002_02275dd4[];

#endif /* GAME_OV002_SHARED_H_ */
