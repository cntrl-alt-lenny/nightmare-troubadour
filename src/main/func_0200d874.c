typedef struct ModelTexture {
    int unk0[6];
    int address;
    int unk1c;
} ModelTexture;

typedef struct TextureOverride {
    ModelTexture texture;
    int index;
} TextureOverride;

typedef struct Object3d {
    char pad0[0xbac];
    TextureOverride textureOverrides[8];
} Object3d;

int func_0200d874(Object3d *object, int index, int address, ModelTexture *texture) {
    int i;
    ModelTexture *entry;

    for (i = 0; i < 8; i++) {
        if (object->textureOverrides[i].index < 0 || index == object->textureOverrides[i].index) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    entry = &object->textureOverrides[i].texture;
    *entry = *texture;
    entry->address = address;
    object->textureOverrides[i].index = index;
    return 1;
}
