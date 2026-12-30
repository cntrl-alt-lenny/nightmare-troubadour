#include "../game/object3d.h"

int TextureVram_CancelObjectUploads(void *key) {
    TextureVram *state = &gTextureVram;
    u16 i = data_0218486c.firstUpload;

    if (i != data_0218486c.nextUpload) {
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
