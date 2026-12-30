#include "game/sound_load.h"
#include "game/library_objects.h"
#include <nnsys/fnd.h>
#include <nitro/fs.h>
typedef struct {
    char pad0[0x20];
    int unk20;
    char pad24[0x1c];
} File;

extern FndList data_021ac2b0;
extern SoundReadSlot data_021ac2bc[];
extern SoundLoadRequest data_021ac424[];
extern unsigned int *data_021ac2ac;
extern SoundBlock **data_021ac2a8;
extern unsigned short data_021ac29c;
extern void *data_021ab754;
extern int FS_OpenFile(void *file, const char *name);
extern int FS_CloseFile(void *arg);

void func_02030a8c(const char *path, const char *path2) {
    File file;
    SoundReadSlot *slot = data_021ac2bc;
    SoundLoadRequest *request = data_021ac424;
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
        request->id = 0;
        request->unk59 = 0;
        request->unk0 = 0;
        request++;
    }
}
