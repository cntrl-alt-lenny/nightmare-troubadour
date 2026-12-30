#include "game/object3d.h"
#include "game/main_shared.h"
#include "game/memory_clear.h"

struct TextureTrackFile {
    char pad0[0x18];
    int count;
    int trackOffset;
};

typedef struct {
    u16 keyCount;
    u16 frameCount;
    int textureOffset;
    int paletteOffset;
    int frameOffset;
} TextureFileData;

typedef struct {
    int active;
    TextureFileData data;
    int unk14;
} TextureFileTrack;

extern void *NNS_FndAllocFromExpHeapEx(void *heap, unsigned int requested, int align);
extern void func_02007564(void *block, int group);

static inline void *AllocBlock(int size, int align, int group) {
    void *block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, size, align);

    if (block != 0) {
        func_02007564(block, group);
    }
    return block;
}

TextureTracks *func_0200db78(TextureTrackFile *base) {
    TextureTracks *animation;
    int count;
    int i;
    TextureFileTrack *src;

    animation = AllocBlock(sizeof(*animation), 0x20, 0);
    if (animation != 0) {
        MI_CpuClear32(animation, sizeof(*animation));
        count = base->count;
        animation->count = count;
        animation->tracks = AllocBlock(count * sizeof(*animation->tracks), 0x20, 0);
        if (animation->tracks == 0) {
            goto allocationFailed;
        }
        for (i = 0; i < count; i++) {
            animation->tracks[i] = AllocBlock(sizeof(TextureTrack), 0x20, 0);
            if (animation->tracks[i] == 0) {
                goto allocationFailed;
            }
            MI_CpuClear32(animation->tracks[i], sizeof(TextureTrack));
        }
        src = (TextureFileTrack *)((char *)base + base->trackOffset);
        for (i = 0; i < count; i++, src++) {
            TextureFileData *data = &src->data;

            animation->tracks[i]->active = src->active;
            if (src->active != 0) {
                animation->tracks[i]->curve.count = data->keyCount;
                animation->tracks[i]->curve.duration = data->frameCount;
                /* Adding byte pointers changes the three offset loads. These offsets are relative to the file base. */
                animation->tracks[i]->curve.textures = (void *)(data->textureOffset + (unsigned int)base);
                animation->tracks[i]->curve.palettes = (void *)(data->paletteOffset + (unsigned int)base);
                animation->tracks[i]->curve.starts = (void *)(data->frameOffset + (unsigned int)base);
            }
        }
    }
    return animation;

allocationFailed: /* Both the track table and its entries share this allocation failure exit. */
    return 0;
}
