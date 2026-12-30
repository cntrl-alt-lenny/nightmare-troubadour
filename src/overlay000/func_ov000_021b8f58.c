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

unsigned char func_ov000_021b8f58(G3dResFile *file) {
    int offset = *(int *)((char *)file + file->headerSize);

    return ((G3dMdlSet *)((char *)file + offset))->unk9;
}
