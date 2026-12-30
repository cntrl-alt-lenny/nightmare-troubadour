typedef unsigned int u32;
typedef unsigned short u16;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    int unk0;
    u32 version : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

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

extern const LanguageCodes data_02067ca0;
extern char data_02067d70[];
extern const char data_02067d74[];
extern Struct_02096fa8 data_02096fa8;
extern HeapInfo data_02096f64;

extern int String_Find(const char *text, const char *pattern);
extern char *strcpy(char *dst, const char *src);
extern void FS_InitFile(File *file);
extern int FS_OpenFile(void *file, const char *name);
extern int FS_CloseFile(void *arg);
extern int func_0204e3a0(void *file, void *dst, int length);
extern int func_0204e334(File *file, int offset, int origin);
extern void DC_StoreRange(const void *start, u32 size);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern u32 Heap_GetLargestAlignedSpace(void *heap, int alignment);
extern void func_02007564(void *block, int group);
extern void func_02007320(void *p);
extern void func_0204ae18(const void *src, void *dst);
extern void Compression_InitLzUnpacker(Unpacker *unpacker, void *dst, int *header);
extern int func_0204af38(Unpacker *unpacker, const void *src, int length);

void *func_02006d98(const char *name, int align) {
    LanguageCodes codes = data_02067ca0;
    File file;
    char path[0x100];
    Unpacker unpacker;
    int header;
    void *dst;
    int compressed;
    int mark;
    int opened;
    const char *wildcard;

    wildcard = data_02067d74;
    if (String_Find(name, data_02067d70) != -1) {
        compressed = 1;
    } else {
        compressed = 0;
    }
    mark = String_Find(name, wildcard);
    if (mark != -1) {
        strcpy(path, name);
        name = path;
        path[mark] = *codes.unk0[data_02096fa8.version];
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

        func_0204e3a0(&file, &header, offset);
        DC_StoreRange(&header, offset);
        dst = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, (u32)header >> 8, align);
        if (dst != 0) {
            func_02007564(dst, 0);
        }
        space = Heap_GetLargestAlignedSpace(data_02096f64.unk2c, 4);
        if ((int)space >= size) {
            void *src = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, size, align);

            if (src != 0) {
                func_02007564(src, 0);
            }
            func_0204e334(&file, 0, 0);
            func_0204e3a0(&file, src, size);
            FS_CloseFile(&file);
            func_0204ae18(src, dst);
            func_02007320(src);
            NNS_FndFreeToExpHeap(data_02096f64.unk2c, src);
        } else {
            void *buffer;

            chunk = size - 4;
            if (space <= chunk) {
                chunk = space;
            }
            buffer = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, chunk, align);
            if (buffer != 0) {
                func_02007564(buffer, 0);
            }
            Compression_InitLzUnpacker(&unpacker, dst, &header);
            while (offset < size) {
                int length = size - offset;

                if ((int)chunk <= length) {
                    length = chunk;
                }
                func_0204e334(&file, offset, 0);
                func_0204e3a0(&file, buffer, length);
                DC_StoreRange(buffer, length);
                func_0204af38(&unpacker, buffer, length);
                offset += length;
            }
            FS_CloseFile(&file);
            func_02007320(buffer);
            NNS_FndFreeToExpHeap(data_02096f64.unk2c, buffer);
        }
        DC_StoreRange(dst, (u32)header >> 8);
        return dst;
    } else {
        int size = file.bottom - file.top;
        void *dst = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, size, align);

        if (dst != 0) {
            func_02007564(dst, 0);
        }
        func_0204e3a0(&file, dst, size);
        FS_CloseFile(&file);
        DC_StoreRange(dst, size);
        return dst;
    }
}
