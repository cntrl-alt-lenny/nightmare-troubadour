typedef unsigned short u16;

typedef struct {
    char pad0[8];
    void *unk8;
    char padc[0xc];
} VramUpload;

typedef struct {
    char pad0[0x1940];
    VramUpload unk1940[0x100];
    u16 unk3140;
    u16 unk3142;
} TextureVram;

typedef struct {
    char pad0[0x40];
    u16 unk40;
    u16 unk42;
} UploadQueue;

extern UploadQueue data_02186228;
extern TextureVram gTextureVram;

int TextureVram_CancelObjectUploads(void *key) {
    TextureVram *state = &gTextureVram;
    u16 i = data_02186228.unk40;

    if (i != data_02186228.unk42) {
        do {
            VramUpload *upload = &state->unk1940[i];
            if (upload->unk8 == key) {
                upload->unk8 = 0;
            }
            i++;
            if (i >= 0x100) {
                i = 0;
            }
        } while (i != state->unk3142);
    }
    return 1;
}
