#include "../game/main_shared.h"

typedef struct TextureTracks {
    int count;
    void **tracks;
} TextureTracks;

extern void func_02007244(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    func_02007244(block);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, block);
}

int func_0200e670(TextureTracks *list) {
    int i;
    int count;

    if (list != 0) {
        count = list->count;
        for (i = 0; i < count; i++) {
            void *block = list->tracks[i];

            if (block != 0) {
                FreeBlock(block);
            }
        }
        FreeBlock(list->tracks);
        FreeBlock(list);
        return 1;
    }
    return 0;
}
