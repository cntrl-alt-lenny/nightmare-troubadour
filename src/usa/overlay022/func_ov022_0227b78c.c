#include "../game/ov022_shared.h"

typedef unsigned char u8;
typedef unsigned int u32;

extern int func_02007be4(int index);
extern int func_02007a58(int index, NamedDeck *entry);
extern int func_02007bf4(int index, int bit);

void func_ov022_0227b78c(void) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    int mask;
    int i;

    scene->unk204 = 0;
    mask = func_02007be4(0);
    for (i = 0; i < 15; i++) {
        if ((mask & (1 << i)) && func_02007a58(i, &scene->unk208[scene->unk204])) {
            if (scene->unk208[scene->unk204].deck.count >= 0x28) {
                scene->unk204++;
            }
        }
    }
    scene->unk1108 = 0;
    for (i = 0; i < 30; i++) {
        if (func_02007bf4(1, i)) {
            scene->unk110c[scene->unk1108++] = i;
        }
    }
}
