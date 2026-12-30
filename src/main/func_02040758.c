typedef struct {
    void *unk0;
    unsigned int unk4;
} FsFileId;

typedef struct {
    unsigned char pad0[0x78];
    FsFileId fileId;
} SndArc;

extern SndArc *gSndArcCurrent;

void func_02040758(FsFileId *out) {
    *out = gSndArcCurrent->fileId;
}
