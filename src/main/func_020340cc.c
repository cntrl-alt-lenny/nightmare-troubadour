typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 magic;
    u16 byteOrder;
    u16 version;
    u32 fileSize;
    u16 headerSize;
    u16 blockCount;
} NarcHeader;

typedef struct {
    u32 magic;
    u32 size;
} NarcBlock;

typedef struct {
    char pad0[0x50];
    NarcHeader *file;
    NarcBlock *fat;
    char *image;
} Archive;

typedef int (*ReadFunc)(Archive *archive, void *dest, u32 offset, u32 size);
typedef int (*WriteFunc)(Archive *archive, const void *src, u32 offset, u32 size);

extern int IsValidArchiveBinary(NarcHeader *header);
extern void FS_InitArchive(Archive *archive);
extern int func_020590c8(const unsigned char *s);
extern int FS_RegisterArchiveName(Archive *archive, const char *name, int length);
extern int func_0204da50(Archive *archive, char *base, unsigned int fatOffset, unsigned int fatSize, unsigned int fntOffset, unsigned int fntSize, ReadFunc readFunc, WriteFunc writeFunc);
extern void FS_ReleaseArchiveName(Archive *archive);

int func_020340cc(Archive *self, const char *name, NarcHeader *file) {
    NarcBlock *fat = 0;
    NarcBlock *fnt = 0;
    NarcBlock *img = 0;
    char *image;
    int i;
    NarcBlock *block;
    int count;

    if (IsValidArchiveBinary(file) == 0) {
        return 0;
    }
    block = (NarcBlock *)((char *)file + file->headerSize);
    count = file->blockCount;
    for (i = 0; i < count; i++) {
        switch (block->magic) {
        case 0x464e5442: /* 'FNTB' */
            fnt = block;
            break;
        case 0x46415442: /* 'FATB' */
            fat = block;
            break;
        case 0x46494d47: /* 'FIMG' */
            img = block;
            break;
        }
        block = (NarcBlock *)((char *)block + block->size);
    }
    FS_InitArchive(self);
    self->file = file;
    self->fat = fat;
    image = (char *)(img + 1);
    self->image = image;
    if (FS_RegisterArchiveName(self, name, func_020590c8((const unsigned char *)name)) == 0) {
        return 0;
    }
    /* The file table has a count before its entries. */
    if (func_0204da50(self, image, (char *)fat + 12 - image, fat->size - 12,
            (char *)(fnt + 1) - image, fnt->size - 8, 0, 0) != 0) {
        return 1;
    }
    FS_ReleaseArchiveName(self);
    return 0;
}
