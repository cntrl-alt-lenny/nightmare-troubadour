typedef struct {
    void *head;
    void *tail;
    unsigned short count;
    unsigned short linkOffset;
} FndList;

typedef struct {
    char pad0[0x20];
    int unk20;
    char pad24[0x1c];
} File;

typedef struct {
    int unk0;
    void *unk4;
    char pad8[0x18];
    unsigned short unk20;
    unsigned short unk22;
} Slot;

typedef struct {
    int unk0;
    int unk4;
    char pad8[0x51];
    unsigned char unk59;
    char pad5a[2];
} Request;

typedef struct Block Block;

extern FndList data_021ac2b0;
extern Slot data_021ac2bc[];
extern Request data_021ac424[];
extern int *data_021ac2ac;
extern Block **data_021ac2a8;
extern unsigned short data_021ac29c;
extern void *data_021ab754;
extern void NNS_FndInitList(FndList *p, unsigned short v);
extern void FS_InitFile(void *file);
extern int FS_OpenFile(void *file, const char *name);
extern int FS_CloseFile(void *arg);

void func_02030a8c(const char *path, const char *path2) {
    File file;
    Slot *slot = data_021ac2bc;
    Request *request = data_021ac424;
    int i;

    NNS_FndInitList(&data_021ac2b0, 0);
    data_021ac2ac = 0;
    data_021ac2a8 = 0;
    data_021ac29c = 0;

    FS_InitFile(&file);
    FS_OpenFile(&file, path);
    for (i = 8; i > 0; i--) {
        slot->unk0 = file.unk20;
        slot->unk4 = 0;
        slot++;
    }
    FS_CloseFile(&file);

    FS_InitFile(&file);
    FS_OpenFile(&file, path2);
    for (i = 2; i > 0; i--) {
        slot->unk0 = 0;
        if (data_021ab754 != 0) {
            slot->unk0 = file.unk20;
        }
        slot->unk4 = 0;
        slot++;
    }
    FS_CloseFile(&file);

    for (i = 0; i < 32; i++) {
        request->unk4 = 0;
        request->unk59 = 0;
        request->unk0 = 0;
        request++;
    }
}
