typedef struct {
    unsigned int signature;
    unsigned int unk04, unk08;
    unsigned short headerSize;
    unsigned short blockCount;
} G3dResFile;

typedef struct {
    unsigned char pad0[9];
    unsigned char unk9;
} G3dMdlSet;

extern void *NNS_G3dGetMdlSet(G3dResFile *file);

unsigned char func_ov000_021b8f6c(G3dResFile *file) {
    G3dMdlSet *set = NNS_G3dGetMdlSet(file);

    return set->unk9;
}
