typedef struct SndHeap SndHeap;

typedef struct {
    char pad0[0x20];
    int top;
    int bottom;
    int position;
    char pad2c[0x20];
} File;

typedef struct {
    char pad0[0x10];
    int symbolOffset;
    int symbolSize;
    int infoOffset;
    int infoSize;
    int fatOffset;
    int fatSize;
    char pad28[0xc];
    File file;
    void *fat;
    void *symbols;
    void *info;
} SndArc;

typedef void (*SndHeapDisposeCallback)(void *memory, int size, SndArc *arc);

extern int func_0204e334(File *file, int offset, int origin);
extern int func_0204e3a0(void *file, void *dst, int length);
extern void *NNS_SndHeapAlloc(SndHeap *heap, int size, SndHeapDisposeCallback dispose, void *disposeArg1, int disposeArg2);
extern void func_02040708(void *memory, int size, SndArc *arc);
extern void func_020406fc(void *memory, int size, SndArc *arc);
extern void func_020406f0(void *memory, int size, SndArc *arc);

int func_02040acc(SndArc *arc, SndHeap *heap, int loadSymbols) {
    int length;

    if (!func_0204e334(&arc->file, 0, 0)) {
        return 0;
    }
    if (func_0204e3a0(&arc->file, arc, 0x30) != 0x30) {
        return 0;
    }
    if (heap != 0) {
        arc->info = NNS_SndHeapAlloc(heap, arc->infoSize, func_02040708, arc, 0);
        if (arc->info == 0) {
            return 0;
        }
        if (!func_0204e334(&arc->file, arc->infoOffset, 0)) {
            return 0;
        }
        length = func_0204e3a0(&arc->file, arc->info, arc->infoSize);
        if (length != arc->infoSize) {
            return 0;
        }
        arc->fat = NNS_SndHeapAlloc(heap, arc->fatSize, func_020406fc, arc, 0);
        if (arc->fat == 0) {
            return 0;
        }
        if (!func_0204e334(&arc->file, arc->fatOffset, 0)) {
            return 0;
        }
        length = func_0204e3a0(&arc->file, arc->fat, arc->fatSize);
        if (length != arc->fatSize) {
            return 0;
        }
        if (loadSymbols && arc->symbolSize != 0) {
            arc->symbols = NNS_SndHeapAlloc(heap, arc->symbolSize, func_020406f0, arc, 0);
            if (arc->symbols == 0) {
                return 0;
            }
            if (!func_0204e334(&arc->file, arc->symbolOffset, 0)) {
                return 0;
            }
            length = func_0204e3a0(&arc->file, arc->symbols, arc->symbolSize);
            if (length != arc->symbolSize) {
                return 0;
            }
        }
    }
    return 1;
}
