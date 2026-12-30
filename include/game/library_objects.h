/* From our own matched code. Plain C types only, because our files define u32 in two ways. Members
 * marked (guess) are not proven; `unk` and `pad` are unknown or unread. */
#ifndef GAME_LIBRARY_OBJECTS_H_
#define GAME_LIBRARY_OBJECTS_H_

#include "game/joint_scale_cache.h"
#include <nitro/vec.h>

typedef struct {
    void *prev;
    void *next;
} FndLink;

typedef struct FndList {
    void *head;
    void *tail;
    unsigned short count;
    unsigned short linkOffset; /* where each object holds its FndLink */
} FndList;                     /* 0xc bytes */

extern FndList gRootHeapList;
extern FndList gSndFreeSeqPlayers;
extern FndList gSndSeqPlayerPriorityList;
extern FndList gSndStrmList;

typedef struct {
    int buffer;
    int volumeOffset;
} SndStreamChannel;

extern SndStreamChannel gNNS_SndStrmChannels[16];

#define FND_LINK(list, object) ((FndLink *)((char *)(object) + (list)->linkOffset))

/* The start of every heap. */
typedef struct FndHeapHead {
    unsigned int signature; /* 'EXPH', 'FRMH' */
    FndLink unk04;
    FndList children;
    void *start;            /* 0x18: of the memory the heap hands out */
    void *end;              /* 0x1c */
    union {
        unsigned int flags; /* 0x20 */
        volatile unsigned int optionWord;
    };
} FndHeapHead;              /* 0x24 bytes */

#define FND_EXPHEAP_SIGNATURE 0x45585048u /* 'EXPH' */
#define FND_FRMHEAP_SIGNATURE 0x46524d48u /* 'FRMH' */
#define FND_MBLOCK_FREE 0x4652            /* 'FR' */

/* The header in front of each block of an exp heap. */
typedef struct FndMBlock {
    unsigned short signature;
    unsigned short attribute;
    unsigned int size; /* of the memory after this header */
    struct FndMBlock *prev;
    struct FndMBlock *next;
} FndMBlock;           /* 0x10 bytes */

typedef struct FndMBlockList {
    FndMBlock *head;
    FndMBlock *tail;
} FndMBlockList;

/* Follows the FndHeapHead of an exp heap. */
typedef struct {
    FndMBlockList freeList;   /* 0x00 */
    FndMBlockList usedList;   /* 0x08 */
    unsigned short groupId;   /* 0x10 (guess) */
    unsigned short allocMode; /* 0x12: bit 0 is cleared at the start (guess) */
} FndExpHeapBody;             /* 0x14 bytes */

/* Follows the FndHeapHead of a frame heap, which hands out memory from both ends. */
typedef struct {
    void *headAlloc; /* 0x00: where the next block from the start goes */
    void *tailAlloc; /* 0x04: where the blocks from the end begin */
    void *states;    /* 0x08: saved states, NULL when there are none (guess) */
} FndFrmHeapBody;

typedef struct SndHeapSection {
    FndList blocks;
    FndLink unk0c;
} SndHeapSection;

typedef struct SndHeap {
    void *frameHeap;
    FndList sectionList; /* list of SndHeapSection */
} SndHeap;               /* 0x10 bytes */

typedef void (*SndHeapDisposeCallback)(void *memory, int size, void *owner, int index);

typedef struct {
    FndLink unk00;
    int size;                       /* 0x08: as asked for */
    SndHeapDisposeCallback dispose; /* 0x0c */
    void *owner;                    /* 0x10: what the memory belongs to, for dispose */
    int index;                      /* 0x14: for dispose */
    int unk18[2];
} SndHeapBlock; /* 0x20 bytes, the memory follows */

#define G2D_SRT_ENABLED 1
#define G2D_SRT_SCALE 2
#define G2D_SRT_ROTZ 4
#define G2D_SRT_TRANS 8

/* How a cell is scaled, turned and moved. */
typedef struct G2dSrtControl {
    int type; /* the values are set only when this is G2D_SRT_ENABLED */
    int scaleX, scaleY;
    short x, y;           /* 0x0c */
    unsigned short rotZ;  /* 0x10 */
    unsigned short flags; /* 0x12: the G2D_SRT_... bits of what was set */
} G2dSrtControl;          /* 0x14 bytes */

#define G2D_CELL_BANK_BOUNDS 1 /* cells are 16 bytes, else 8 */

typedef struct {
    unsigned int src;
    unsigned int size;
} G2dCellTransfer;

typedef struct {
    unsigned int unk00;
    G2dCellTransfer *cells; /* one per cell */
} G2dCellTransferData;

/* A loaded cell bank; the OBJ data follows the cells. */
typedef struct G2dCellBank {
    unsigned short cellCount;
    unsigned short flags;
    unsigned char *cells;
    int unk08;
    G2dCellTransferData *transfer; /* 0x0c: NULL when pictures are not streamed */
    int unk10;
    void *unk14;
} G2dCellBank;

typedef struct {
    unsigned int words[4];
} G3dResName;

typedef struct {
    unsigned char testBit;
    unsigned char child[2];
    unsigned char entryIndex;
} G3dDictNode;

/* A named table inside a resource file. */
typedef struct {
    unsigned char unk0;
    unsigned char entryCount;
    unsigned short unk02;
    unsigned short unk4;
    unsigned short entriesOffset; /* 0x06: to the G3dDictEntries, from the dictionary */
    G3dDictNode nodes[1];         /* 0x08 */
} G3dDictionary;

typedef struct {
    unsigned short entrySize;
    unsigned short namesOffset; /* to the G3dResNames, from here */
    unsigned char data[];       /* the entries, entrySize bytes each */
} G3dDictEntries;

/* The header of a resource file. */
typedef struct G3dResFile {
    unsigned int signature;
    unsigned int unk04, unk08;
    unsigned short headerSize; /* 0x0c: the block offsets follow the header */
    unsigned short blockCount; /* 0x0e */
} G3dResFile;

#define G3D_SIGNATURE_BTX0 0x30585442 /* 'BTX0' */

typedef struct G3dModel {
    unsigned int unk00;
    unsigned int sbcOffset;      /* 0x04: the commands */
    unsigned int materialOffset; /* 0x08: to the G3dMaterialSet, from the model */
    unsigned int shapeOffset;
    unsigned int envelopeOffset;
    char unk14;
    unsigned char jointMode;
    unsigned char textureMatrixMode;
    unsigned char unk17;
    unsigned char materialCount; /* 0x18: G3d_SetAllCullModes */
    unsigned char unk19[3];
    unsigned int positionScale, alternatePositionScale;
} G3dModel;

void func_0203ab1c(G3dModel *model, int value);
void func_0203abf4(G3dModel *model, int value);

typedef struct {
    unsigned short texDictOffset;  /* to the dictionary of texture names, from here */
    unsigned short plttDictOffset; /* to the dictionary of palette names */
    G3dDictionary materials;       /* 0x04: the data of an entry is the offset of a material */
} G3dMaterialSet;

/* The data of an entry in the texture and palette dictionaries of a model. */
typedef struct {
    unsigned short listOffset; /* to the material numbers, from the G3dMaterialSet */
    unsigned char count;
    unsigned char flags; /* bit 0: bound */
} G3dBindList;

/* A material as the model file holds it. */
typedef struct G3dMaterial {
    unsigned short kind;           /* picks the function of gG3dMaterialFuncs that applies it */
    unsigned char unk02[2];
    unsigned int diffAmb;          /* 0x04 */
    unsigned int specEmi;          /* 0x08 */
    unsigned int polygonAttr;      /* 0x0c */
    unsigned int polygonAttrMask;  /* 0x10: the bits taken from polygonAttr */
    unsigned int texImageParam;    /* 0x14 */
    unsigned short unk18[2];
    unsigned short plttBase;       /* 0x1c */
    unsigned short flags;          /* 0x1e: G3D_MAT_... */
    unsigned short width, height;  /* 0x20: the texture size the model was made for */
    int magW, magH;                /* 0x24: real size over that size, 1.0 = 0x1000 */
} G3dMaterial;                     /* optional texture matrix data follows at 0x2c */

#define G3D_MAT_TEXMTX_USE 0x0001
#define G3D_MAT_TEXMTX_SCALE_ONE 0x0002
#define G3D_MAT_TEXMTX_ROT_ZERO 0x0004
#define G3D_MAT_TEXMTX_TRANS_ZERO 0x0008
#define G3D_MAT_WIREFRAME 0x0020
#define G3D_MAT_EFFECT_MTX 0x2000

/* A material ready to be sent, after animation. */
typedef struct G3dMatResult {
    unsigned int flags; /* G3D_RESULT_... */
    unsigned int diffAmb;
    unsigned int specEmi;
    unsigned int polygonAttr;
    unsigned int texImageParam; /* 0x10 */
    unsigned int plttBase;
    int scaleS, scaleT;            /* 0x18 */
    short rotSin, rotCos;          /* 0x20 */
    int transS, transT;            /* 0x24 */
    unsigned short width, height;  /* 0x2c */
    int magW, magH;                /* 0x30 */
} G3dMatResult;                    /* 0x38 bytes */

#define G3D_RESULT_SCALE_ONE 0x01
#define G3D_RESULT_ROT_ZERO 0x02
#define G3D_RESULT_TRANS_ZERO 0x04
#define G3D_RESULT_TEXMTX 0x08
#define G3D_RESULT_TEXMTX_TO_SEND 0x18 /* 0x08 or 0x10 */
#define G3D_RESULT_WIREFRAME 0x20

typedef struct G3dAnmObj G3dAnmObj;
typedef struct G3dRenderState G3dRenderState;
extern G3dRenderState *gG3dRenderState;
typedef void (*G3dSbcCallback)(G3dRenderState *state);

#define G3D_OBJ_RECORD 0x01       /* becomes G3D_STATE_RECORD */
#define G3D_OBJ_NO_GE_COMMANDS 0x02
#define G3D_OBJ_HINTS_OLD 0x10    /* the three hint fields have to be made again */

#define G3D_JOINT_SCALE_ONE 0x01
#define G3D_JOINT_ROT_ZERO 0x02
#define G3D_JOINT_TRANS_ZERO 0x04
#define G3D_JOINT_SCALE_FACTOR_ONE 0x08
#define G3D_JOINT_INVERSE_PARENT_SCALE_ONE 0x10

/* The transform of one joint (node), as its animations leave it. */
typedef struct {
    int flags;          /* G3D_JOINT_... */
    int scale[3];       /* 0x04 */
    union {
        struct {
            int scaleFactor[3]; /* Si3d uses the parent scale, Maya its reciprocal. */
            int inverseParentScale[3];
        };
        ScalePair parent; /* 0x10, copied from the parent cache by GetJointScaleSi3d */
        Vec3 parentInverse; /* GetJointScaleMaya copies only the inverse here */
    };
    union {
        int rotation[9];
        Vec3 axes[3];
    };                  /* 0x28 */
    int translation[3]; /* 0x4c */
} G3dJointResult;       /* 0x58 bytes */

struct G3dAnmObj {
    int unk00, weight;
    struct G3dAnmData {
        union {
            unsigned char header[4];
            struct { unsigned char category, revision; unsigned short subtype; };
        };
        unsigned short frameCount;
    } *data;                       /* 0x08 */
    union {
        void (*func)(G3dJointResult *joint, G3dAnmObj *object, int index);
        void (*visibility)(unsigned int *visible, G3dAnmObj *object, unsigned int index);
        int (*material)(G3dMatResult *result, G3dAnmObj *object, int index);
    };
    G3dAnmObj *next;                /* 0x10 */
    void *texture;                 /* 0x14 */
    unsigned char priority;
    unsigned char count;
    unsigned short map[1];         /* 0x1a: count entries */
};

typedef int G3dBlendMat(G3dMatResult *result, G3dAnmObj *anm, int material);
typedef int G3dBlendJnt(G3dJointResult *result, G3dAnmObj *anm, int node);
typedef int G3dBlendVis(unsigned int *visible, G3dAnmObj *anm, int node);

typedef struct G3dRenderObj {
    unsigned int flags; /* G3D_OBJ_... */
    G3dModel *model;
    G3dAnmObj *matAnm;  /* 0x08 */
    G3dBlendMat *matAnmFunc;
    G3dAnmObj *jntAnm;  /* 0x10 */
    G3dBlendJnt *jntAnmFunc; /* 0 when not handled */
    G3dAnmObj *visAnm;  /* 0x18 */
    G3dBlendVis *visAnmFunc; /* asked by NODE when visAnm is set */
    G3dSbcCallback callback; /* 0x20 */
    unsigned char callbackCommand;
    unsigned char callbackTiming;
    unsigned char unk26[2];
    G3dSbcCallback initCallback; /* 0x28: called before the first command */
    void *unk2c;
    unsigned char *sbc; /* 0x30: commands to run instead of the model's */
    G3dJointResult *recordedJoints; /* 0x34 */
    G3dMatResult *recordedMaterials; /* 0x38 */
    unsigned int matHints[2];        /* 0x3c: one bit for each material that is animated */
    unsigned int jntHints[2];        /* 0x44 */
    unsigned int visHints[2];        /* 0x4c */
} G3dRenderObj;

#define G3D_STATE_VISIBLE 0x001      /* the node being drawn shows (guess) */
#define G3D_STATE_TRANSPARENT 0x002  /* the material has alpha 0 */
#define G3D_STATE_MATERIAL_SET 0x008
#define G3D_STATE_SKIP 0x040         /* set by a callback to skip the step that follows */
#define G3D_STATE_RECORD 0x080
#define G3D_STATE_NO_GE_COMMANDS 0x100
#define G3D_STATE_SKIP_DRAWING 0x200 /* most drawing commands only step over their arguments */

/* Commands of a model's list, as far as they index the callbacks. */
#define G3D_SBC_NOP 0
#define G3D_SBC_RET 1
#define G3D_SBC_NODE 2
#define G3D_SBC_MTX 3
#define G3D_SBC_MAT 4
#define G3D_SBC_SHP 5
#define G3D_SBC_BB 7
#define G3D_SBC_BBY 8
#define G3D_SBC_CALLDL 10
#define G3D_SBC_ENVMAP 12
#define G3D_SBC_PRJMAP 13

struct G3dRenderState {
    unsigned char *pc; /* the command being run */
    G3dRenderObj *renderObj;
    unsigned int flags; /* 0x08: G3D_STATE_... */
    G3dSbcCallback callback[32];
    unsigned char callbackTiming[32]; /* 0x8c: which of a command's points 1, 2, 3 calls it */
    unsigned char visibilityNode;
    unsigned char material; /* 0xad: the present one */
    unsigned char node; /* 0xae: of the present node command */
    unsigned char unkaf;
    G3dMatResult *matResult; /* 0xb0 */
    G3dJointResult *jointResult; /* 0xb4: of the node command that runs */
    unsigned int *visibilityResult;
    unsigned int matCached[2]; /* 0xbc: materials whose result is already made */
    unsigned int unitScale[2]; /* 0xc4: one bit per joint with unit scale */
    unsigned int unkcc[2];
    void *nodeDictionary;     /* at 0x40 in the model */
    unsigned char *materials; /* 0xd8: the G3dMaterialSet */
    unsigned char *shapeDictionary;
    unsigned int positionScale, alternatePositionScale;
    void (*jointScaleFunc)(G3dJointResult *result, const void *data, unsigned char *pc,
        int nodeFlags); /* 0xe8 */
    void (*sendJointSrtFunc)(G3dJointResult *result);
    void (*sendTexMtx)(G3dMatResult *result); /* 0xf0 */
    G3dMatResult tmpMatResult;                /* 0xf4 */
    G3dJointResult tmpJointResult;            /* 0x12c */
    unsigned int tmpVisibilityResult;
}; /* 0x188 bytes */

/* GlbInit writes the last word at 0x260. Some matrices also have their own labels. */
typedef struct {
    union {
        unsigned int words[0x100 / 4];
        struct {
            char unk00[0x94];
            unsigned int diffAmb;     /* 0x94: taken where a material does not give its own */
            unsigned int specEmi;     /* 0x98 */
            unsigned int polygonAttr; /* 0x9c */
            char unka0[0x4c];
            struct { int scaleX, scaleY, scaleZ; };
            unsigned int texImageParam;
            unsigned int flags; /* 0xfc: bits 0 and 1 say how the camera is split between the matrices */
        };
    };
    unsigned int tail[]; /* 0x100 */
} G3dGlobal;

/* A texture resource as the binding functions use it. */
typedef struct G3dTex {
    unsigned char unk00[8];
    unsigned int texKey; /* 0x08: the low half: VRAM address of the textures, in 8-byte units */
    unsigned short texSize; /* 0x0c: in 8-byte units */
    unsigned char unk0e[2];
    unsigned short texFlags; /* 0x10: bit 0: in VRAM */
    unsigned char unk12[2];
    unsigned int texDataOffset; /* 0x14: from the resource */
    unsigned int tex4x4Key;     /* 0x18: the same for the 4x4 compressed ones */
    unsigned short tex4x4Size;  /* 0x1c */
    unsigned char unk1e[2];
    unsigned short tex4x4Flags; /* 0x20 */
    unsigned char unk22[2];
    unsigned int tex4x4DataOffset;  /* 0x24 */
    unsigned int tex4x4IndexOffset; /* 0x28: the palette indices of the 4x4 blocks */
    unsigned int plttKey;           /* 0x2c */
    unsigned short plttSize;        /* 0x30: in 8-byte units */
    unsigned short plttFlags;       /* 0x32: bit 0: in VRAM */
    unsigned short plttDictOffset;  /* 0x34 */
    unsigned char unk36[2];
    unsigned int plttDataOffset; /* 0x38 */
    G3dDictionary texDict;       /* 0x3c */
} G3dTex;

typedef struct {
    unsigned int texImageParam;
    unsigned int size; /* width in bits 0-10, height in bits 11-21 */
} G3dTexDictData;

typedef struct {
    unsigned short offset;
    unsigned short flags; /* bit 0: the address is in other units (four colours) */
} G3dPlttDictData;

/* Moves a value to a target over a number of frames. */
typedef struct SndFader {
    int start;
    int target;
    int frame;
    int frameCount;
} SndFader;

typedef struct {
    FndList playerList; /* the sequence players that play for it */
    FndList heapList;   /* 0x0c: its free heaps */
    int maxPlayers;     /* 0x18 */
    unsigned int channels; /* 0x1c: mask of the channels allowed, 0 for no limit */
    unsigned char volume;  /* 0x20 */
    unsigned char unk21[3];
} SndPlayerGroup; /* 0x24 bytes */

struct SndHandle;
struct SndSeqPlayer;

/* A heap that one sequence player of a group borrows; its memory follows. */
typedef struct {
    FndLink unk00;
    void *heap;                  /* 0x08: the SndHeap */
    struct SndSeqPlayer *player; /* 0x0c: the borrower */
    int unk10;
} SndPlayerHeap;

#define SND_SEQPLAYER_STOPPED 0
#define SND_SEQPLAYER_PLAYING 1
#define SND_SEQPLAYER_FADING_OUT 2

typedef struct SndSeqPlayer {
    struct SndHandle *handle;
    SndPlayerGroup *group; /* 0x04 */
    SndPlayerHeap *heap;   /* 0x08 */
    char unk0c[0x10];
    SndFader fader;        /* 0x1c: volume, 8 fraction bits */
    unsigned char status;  /* 0x2c: SND_SEQPLAYER_... */
    unsigned char started; /* 0x2d: the command tag was processed */
    unsigned char paused;
    unsigned char startPending; /* 0x2f */
    unsigned int commandTag;    /* 0x30 */
    unsigned short seqType;     /* 0x34: 1 sequence, 2 sequence archive */
    unsigned short unk36;
    unsigned short seqNo;    /* 0x38: of the sequence or of the archive */
    unsigned short seqIndex; /* 0x3a: in the archive */
    unsigned char playerNo;  /* 0x3c */
    unsigned char priority;  /* 0x3d */
    short decibel;           /* 0x3e: the volume last sent, in tenths of a decibel */
    unsigned char initialVolume;
    unsigned char volume; /* 0x41 */
    unsigned char unk42[2];
} SndSeqPlayer; /* 0x44 bytes */

#include "sound_handle.h"

/* One sequence of a sequence archive. */
typedef struct {
    unsigned int offset;
    unsigned short bankNo;         /* 0x04 */
    unsigned char volume;          /* 0x06 */
    unsigned char channelPriority; /* 0x07 */
    unsigned char playerPriority;  /* 0x08 */
    unsigned char playerNo;        /* 0x09 */
} SndSeqArcSeqInfo;

/* A sequence that has its own file, NNS_SndArcGetSeqInfo. */
typedef struct {
    unsigned int unk00;
    unsigned short bankNo;         /* 0x04 */
    unsigned char volume;          /* 0x06 */
    unsigned char channelPriority; /* 0x07 */
    unsigned char playerPriority;  /* 0x08 */
    unsigned char playerNo;        /* 0x09 */
} SndSeqInfo;

/* The file of a sequence or of a sequence archive. */
typedef struct {
    unsigned char unk00[0x18];
    int dataOffset; /* 0x18: to the notes, from the start of the file */
} SndSeqFile;

/* What NNSi_SndArcLoadSeq and NNSi_SndArcLoadBank load if it is not in memory yet. */
#define SND_LOAD_SEQ 1
#define SND_LOAD_BANK 2
#define SND_LOAD_WAVES 4

typedef struct PmCallback {
    void (*func)(void *arg);
    void *arg;
    struct PmCallback *next;
} PmCallback;

#define SND_STRM_SET_UP 1
#define SND_STRM_STARTED 2

/* Called to fill the buffers, one per channel: with status 0 once at set-up, for the whole buffer,
 * then with status 1 for one block at a time. */
typedef void (*SndStrmCallback)(int status, int channelCount, void **buffers, unsigned int length,
    int format, void *arg);

typedef struct SndStrm {
    FndLink unk00;
    PmCallback sleep;  /* 0x08 */
    PmCallback wake;   /* 0x14 */
    int format;              /* 0x20 */
    unsigned int flags;      /* 0x24: SND_STRM_... */
    int bufferSize;          /* 0x28: per channel */
    int interval;            /* 0x2c: blocks in the buffer (guess) */
    SndStrmCallback callback; /* 0x30 */
    void *callbackArg;       /* 0x34 */
    int curBlock;            /* 0x38 (guess) */
    int volume;              /* 0x3c */
    int alarmNo;             /* 0x40 */
    unsigned int channelMask; /* 0x44 */
    int channelCount;        /* 0x48 */
    unsigned char channelNo[0x24]; /* 0x4c: channelCount of them; where the stream ends is open:
                                    * sound.h gives it only 0x5c bytes */
} SndStrm;                         /* 0x70 bytes as declared (guess) */

typedef struct SndArcStrmPlayer SndArcStrmPlayer;

/* The file starts at +0x5c, overlapping unused channel slots at the end
 * of the general stream view. The player loop advances 0x15c bytes. */
struct SndArcStrmPlayer {
    union {
        SndStrm strm;
        struct {
            unsigned char pad0[0x5c];
            unsigned char file[0x48];
        };
    };
    unsigned char pada4[0x40];
    SndFader fader; /* 0xe4 */
    unsigned char padf4[0x18];
    int active : 1;
    int playing : 1;
    int startRequested : 1;
    int fadingOut : 1;
    int unk110;
    int prepared;
    char pad118[4];
    int channelRefs;
    char pad120[0x28];
    int *unk148;
    char pad14c[4];
    int initialVolume;
    int decibel;
    char pad158[4];
};

typedef struct {
    char pad0[0x498];
    unsigned char mutex[0x14];
    FndList unk4AC;
} StreamWork;

extern StreamWork *data_021b22d4;

#define SND_CAPTURE_REVERB 0
#define SND_CAPTURE_EFFECT 1

/* The one capture that runs: two buffers, left and right. */
typedef struct {
    int active;
    int type;   /* 0x04: SND_CAPTURE_... */
    int unk08;
    char *buffer[2];           /* 0x0c */
    unsigned int bufferSize;   /* 0x14: of each */
    int unk18;
    int blockIndex;            /* 0x1c */
    int lockedChannels;        /* 0x20 */
    int timerChannels;         /* 0x24: the channels started and stopped with the capture */
    int captureMask;           /* 0x28 */
    int alarmNo;               /* 0x2c: -1 for none */
    char unk30[0xc];
    SndFader fader;            /* 0x3c: volume, 8 fraction bits */
    int fadingOut;             /* 0x4c */
    int volume;                /* 0x50: the volume last set */
} SndCapture;                  /* 0x54 bytes */

extern SndCapture gNNSi_SndCaptureState;

/* A wave archive in memory: the header, then for each wave its address, or its offset from the
 * start of the archive (below 0x02000000), then, when its waves are loaded one by one, one file
 * offset per wave. */
typedef struct SndWaveArc {
    unsigned char unk00[8];
    unsigned int fileSize; /* 0x08 */
    unsigned char unk0c[0xc];
    struct SndWaveArcLink *firstLink; /* 0x18: the first bank slot that uses this archive */
    unsigned char unk1c[0x1c];
    unsigned int waveCount; /* 0x38 */
    unsigned int waveOffset[]; /* 0x3c */
} SndWaveArc;

/* A bank's use of one wave archive, in the list of those that use the same archive. */
typedef struct SndWaveArcLink {
    SndWaveArc *waveArc;
    struct SndWaveArcLink *next; /* 0x04 */
} SndWaveArcLink;

#define SND_WAVE_ARC_HEADER_SIZE 0x3c /* up to waveOffset */

/* A bank: for each instrument its type in the low byte and the offset of its data above it. */
typedef struct SndBank {
    unsigned char unk00[0x18];
    SndWaveArcLink waveArcLink[4]; /* 0x18 */
    unsigned int instCount;     /* 0x38 */
    unsigned int instOffset[1]; /* 0x3c */
} SndBank;

typedef struct {
    unsigned short waveNo;
    unsigned short waveArcSlot; /* of the bank */
    char unk04[0x6];
} SndInstParam;

typedef struct {
    unsigned char type; /* 1 is a wave of a wave archive */
    unsigned char unk01;
    SndInstParam param; /* 0x02 */
} SndInstData;

/* Where a walk over the instrument entries of a bank has got to. */
typedef struct SndInstCursor {
    unsigned int instNo;
    unsigned int subNo; /* within an instrument of type 16 or 17, which has several entries */
} SndInstCursor;

/* The file table of a sound archive. */
typedef struct {
    unsigned int offset; /* in the archive */
    unsigned int size;
    void *address;         /* 0x08: where it is in memory, 0 if it is not */
    unsigned int unk0c;
} SndArcFile;

typedef struct {
    unsigned char unk00[8];
    unsigned int count;  /* 0x08 */
    SndArcFile files[1]; /* 0x0c */
} SndArcFat;

#endif
