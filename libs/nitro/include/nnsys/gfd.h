/* nnsys/gfd.h: NitroSystem: texture memory for one frame.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_GFD_H_
#define NNSYS_GFD_H_

#ifdef __cplusplus
extern "C" {
#endif

/* The texture manager has two active lists. The palette manager has one.
 * Both keep their spare list nodes in a buffer supplied by the caller. */
typedef struct VramNode {
    unsigned int start, size;
    struct VramNode *prev, *next;
} VramNode;

typedef struct {
    VramNode *head, *compressed, *spare;
    unsigned int bytes, compressedBytes;
    VramNode *work;
    unsigned int workBytes;
} TextureManager;

typedef struct {
    VramNode *head, *spare;
    unsigned int bytes;
    VramNode *work;
    unsigned int workBytes;
} PaletteManager;

extern TextureManager data_021ad8e4;
extern PaletteManager data_021ad900;
void func_02034b28(VramNode **head);
void func_02035074(unsigned int bytes, void *work, unsigned int workBytes, int useAsDefault);

/* useAsDefault: the general allocation functions then use this manager. */
void NNS_GfdInitFrmTexVramManager(unsigned int slots, int useAsDefault);
void NNS_GfdInitFrmPlttVramManager(int size, int useAsDefault);

#ifdef __cplusplus
}
#endif

#endif
