typedef struct {
    void *archive;
    unsigned int fileId;
} FSFileID;

typedef struct {
    unsigned char pad0[0x30];
    int fileOpen;
    unsigned char file[0x44];
    FSFileID fileId;
    void *fat;
    void *symbols;
    void *info;
} SndArc;

typedef struct SndHeap SndHeap;

extern SndArc *gSndArcCurrent;

extern int FS_ConvertPathToFileID(FSFileID *fileId, const char *path);
extern void FS_InitFile(void *file);
extern int FS_OpenFileFast(void *file, FSFileID fileId);
extern int func_02040acc(SndArc *arc, SndHeap *heap, int loadSymbols);

void func_02040ce8(SndArc *arc, const char *path, SndHeap *heap, int loadSymbols) {
    arc->info = 0;
    arc->fat = 0;
    arc->symbols = 0;
    if (!FS_ConvertPathToFileID(&arc->fileId, path)) {
        return;
    }
    FS_InitFile(arc->file);
    if (!FS_OpenFileFast(arc->file, arc->fileId)) {
        return;
    }
    arc->fileOpen = 1;
    if (func_02040acc(arc, heap, loadSymbols)) {
        gSndArcCurrent = arc;
    }
}
