#ifndef GAME_MODEL_RESOURCES_H_
#define GAME_MODEL_RESOURCES_H_

#include "../game/library_objects.h"

typedef struct Ov022_0225f320 {
    G3dResFile *unk0;
    void *unk4;
    void *unk8;
    G3dModel *unkC;
    G3dRenderObj unk10;
} Ov022_0225f320;                   /* 0x64 bytes */

extern void G3d_InstallCommandBuffer(int *p);
extern void G3d_ResetMatrixStacks(void);
extern int NNS_G3dBindMdlPltt(G3dModel *model, G3dTex *tex);
extern int NNS_G3dBindMdlTex(G3dModel *model, G3dTex *tex);
extern void NNS_G3dGeSendDL(unsigned char *ptr, unsigned int count);
extern void NNS_G3dGeWaitSendDL(void);
extern void NNS_G3dGetCurrentMtx(void *position, void *vector);
extern void *NNS_G3dGetResDataByName(const G3dDictionary *dict, const G3dResName *name);
extern void *NNS_G3dGetTex(G3dResFile *file);
extern void NNS_G3dInit(void);
extern void NNS_G3dMdlSetMdlCullMode(G3dModel *model, int material, int cull);
extern void NNS_G3dMdlSetMdlLightEnableFlag(G3dModel *model, int material, int lights);
extern int NNS_G3dPlttGetRequiredSize(G3dTex *tex);
extern void NNS_G3dPlttLoad(G3dTex *tex, int beginAndEnd);
extern void NNS_G3dPlttSetPlttKey(void *tex, int key);
extern int NNS_G3dResDefaultSetup(void *file);
extern int NNS_G3dTex4x4GetRequiredSize(const unsigned short *p);
extern int NNS_G3dTexGetRequiredSize(const unsigned short *p);
extern void NNS_G3dTexLoad(G3dTex *tex, int beginAndEnd);
extern void NNS_G3dTexSetTexKey(G3dTex *tex, int texKey, int tex4x4Key);
extern void bindMdlPltt_Internal_(G3dMaterialSet *materials, G3dBindList *list, G3dTex *tex,
    G3dPlttDictData *data);
extern void bindMdlTex_Internal_(G3dMaterialSet *materials, G3dBindList *list, G3dTex *tex,
    G3dTexDictData *data);

typedef struct {
    unsigned int unk0;
    char pad4[8];
    unsigned short unkC;
    unsigned short unkE;
} G3dFileHeader;

typedef struct {
    char pad0[4];
    unsigned short numFrames;
    char pad6[2];
    unsigned int unk8, unkc, unk10;
    unsigned short offsets[];
} G3dJointResource;

typedef struct {
    char pad0[8];
    unsigned short textureNames;
    unsigned short paletteNames;
    G3dDictionary dict;
} G3dPatternResource;

typedef struct {
    unsigned short frame;
    unsigned char textureIndex;
    unsigned char paletteIndex;
} G3dPatternKey;

/* The model block of a resource file. */
typedef struct ModelSet {
    char unk00[0x8];
    G3dDictionary models; /* 0x08: the data of an entry is the offset of a model */
} ModelSet;

extern int NNS_G3dBindMdlSet(struct ModelSet *modelSet, G3dTex *tex);

#endif /* GAME_MODEL_RESOURCES_H_ */
