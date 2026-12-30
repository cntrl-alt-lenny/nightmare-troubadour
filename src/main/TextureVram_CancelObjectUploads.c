#include "game/object3d.h"

typedef struct {
    char pad0[0x40];
    u16 unk40;
    u16 unk42;
} UploadQueue;

extern UploadQueue data_02186228;

int TextureVram_CancelObjectUploads(void *key) {
    TextureVram *state = &gTextureVram;
    u16 i = data_02186228.unk40;

    if (i != data_02186228.unk42) {
        do {
            VramUpload *upload = &state->uploads[i];
            if (upload->object == key) {
                upload->object = 0;
            }
            i++;
            if (i >= 0x100) {
                i = 0;
            }
        } while (i != state->nextUpload);
    }
    return 1;
}
