typedef struct Archive Archive;

typedef int (*ReadFunc)(Archive *archive, void *dst, unsigned int offset, unsigned int size);
typedef int (*WriteFunc)(Archive *archive, const void *src, unsigned int offset, unsigned int size);

struct Archive {
    char pad0[0x10];
    unsigned int flags;
    char pad14[8];
    char *base;
    unsigned int fat;
    unsigned int fatSize;
    unsigned int fnt;
    unsigned int fntSize;
    unsigned int fatOffset;
    unsigned int fntOffset;
    void *tableBuffer;
    ReadFunc readFunc;
    WriteFunc writeFunc;
    ReadFunc tableFunc;
};

extern int func_0204e21c(Archive *archive, void *dst, unsigned int offset, unsigned int size);
extern int func_0204e1f0(Archive *archive, const void *src, unsigned int offset, unsigned int size);

int func_0204da50(Archive *archive, char *base, unsigned int fatOffset, unsigned int fatSize,
    unsigned int fntOffset, unsigned int fntSize, ReadFunc readFunc, WriteFunc writeFunc) {
    archive->base = base;
    archive->fatSize = fatSize;
    archive->fatOffset = fatOffset;
    archive->fat = archive->fatOffset;
    archive->fntSize = fntSize;
    archive->fntOffset = fntOffset;
    archive->fnt = archive->fntOffset;
    archive->readFunc = readFunc ? readFunc : func_0204e21c;
    archive->writeFunc = writeFunc ? writeFunc : func_0204e1f0;
    archive->tableFunc = archive->readFunc;
    archive->tableBuffer = 0;
    archive->flags |= 2;
    return 1;
}
