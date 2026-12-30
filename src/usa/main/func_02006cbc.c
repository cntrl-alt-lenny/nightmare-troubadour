#include "../game/library_objects.h"
#include <nitro/fs.h>
#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/save.h"

typedef struct {
    const char *unk0[6];
} LanguageCodes;

typedef struct {
    char pad0[0x20];
    int top;
    int bottom;
    int position;
    char pad2c[0x18];
} File;

typedef struct {
    void *dst;
    int remaining;
    char pad8[8];
} Unpacker;

extern const LanguageCodes data_02067060;
extern char data_02067130[];
extern const char data_02067134[];

extern int func_02006bbc(const char *text, const char *pattern);
extern char *strcpy(char *dst, const char *src);
extern int FS_OpenFile(void *file, const char *name);
extern int FS_CloseFile(void *arg);
extern int FS_ReadFile(void *file, void *dst, int length);
extern void DC_StoreRange(const void *start, u32 size);
extern unsigned int Heap_GetLargestAlignedSpace(FndHeapHead *heap, int alignment);
extern void func_02007488(void *block, int group);
extern void func_02007244(void *block);
extern void func_0204a1d4(const void *src, void *dst);
extern void Compression_InitLzUnpacker(Unpacker *unpacker, void *dst, int *header);
extern int func_0204a2f4(Unpacker *unpacker, const void *src, int length);

void *func_02006cbc(const char *name, int align) {
    LanguageCodes codes = data_02067060;
    File file;
    char path[0x100];
    Unpacker unpacker;
    int header;
    void *dst;
    int compressed;
    int mark;
    int opened;
    const char *wildcard;

    wildcard = data_02067134;
    if (func_02006bbc(name, data_02067130) != -1) {
        compressed = 1;
    } else {
        compressed = 0;
    }
    mark = func_02006bbc(name, wildcard);
    if (mark != -1) {
        strcpy(path, name);
        name = path;
        path[mark] = *codes.unk0[gSave.language];
    }
    FS_InitFile(&file);
    opened = FS_OpenFile(&file, name);
    if (opened == 0 && mark != -1) {
        path[mark] = *codes.unk0[1];
        opened = FS_OpenFile(&file, name);
    }
    if (opened == 0) {
        return 0;
    }
    if (compressed) {
        u32 chunk;
        int size = file.bottom - file.top;
        int offset = 4;
        u32 space;

        FS_ReadFile(&file, &header, offset);
        DC_StoreRange(&header, offset);
        dst = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, (u32)header >> 8, align);
        if (dst != 0) {
            func_02007488(dst, 0);
        }
        space = Heap_GetLargestAlignedSpace(data_020956a4.unk2c, 4);
        if ((int)space >= size) {
            void *src = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, size, align);

            if (src != 0) {
                func_02007488(src, 0);
            }
            FS_SeekFile(&file, 0, 0);
            FS_ReadFile(&file, src, size);
            FS_CloseFile(&file);
            func_0204a1d4(src, dst);
            func_02007244(src);
            NNS_FndFreeToExpHeap(data_020956a4.unk2c, src);
        } else {
            void *buffer;

            chunk = size - 4;
            if (space <= chunk) {
                chunk = space;
            }
            buffer = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, chunk, align);
            if (buffer != 0) {
                func_02007488(buffer, 0);
            }
            Compression_InitLzUnpacker(&unpacker, dst, &header);
            while (offset < size) {
                int length = size - offset;

                if ((int)chunk <= length) {
                    length = chunk;
                }
                FS_SeekFile(&file, offset, 0);
                FS_ReadFile(&file, buffer, length);
                DC_StoreRange(buffer, length);
                func_0204a2f4(&unpacker, buffer, length);
                offset += length;
            }
            FS_CloseFile(&file);
            func_02007244(buffer);
            NNS_FndFreeToExpHeap(data_020956a4.unk2c, buffer);
        }
        DC_StoreRange(dst, (u32)header >> 8);
        return dst;
    } else {
        int size = file.bottom - file.top;
        void *dst = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, size, align);

        if (dst != 0) {
            func_02007488(dst, 0);
        }
        FS_ReadFile(&file, dst, size);
        FS_CloseFile(&file);
        DC_StoreRange(dst, size);
        return dst;
    }
}
