#include <runtime/string.h>
#include <nitro/mi.h>
#include "../game/ov022_shared.h"
#include "../game/shared_scene.h"
#include "game/deck_cards.h"
#include "../game/main_shared.h"

extern int data_02093440[2];
extern DeckCards data_02095d00;
extern char data_0209347c[2][0x18];
extern char data_0209347a[2];

extern BOOL Wireless_IsParent(void);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void func_02012400(DeckCards *deck, u32 seed);
extern int func_02012d44(void);
extern void *func_02012a7c(int index);
extern int func_02012960(DeckCards *deck, const char *path);
extern char *func_ov022_0227bb2c(int row);
extern int func_ov022_0227bad0(int row);

void func_ov022_0227b86c(int row) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    DeckCards *deck;
    int index;

    deck = (DeckCards *)&data_020934c0[Wireless_IsParent() ? 0 : 1];
    data_02093440[Wireless_IsParent() ? 0 : 1] = 0;
    if (row == 0) {
        Copy32(&data_02095d00, deck, sizeof(DeckCards));
    } else if (row == 1) {
        func_02012400(deck, gSharedState.frame);
        data_02093440[Wireless_IsParent() ? 0 : 1] = func_02012d44() + 1;
    } else {
        index = row - 2;
        if (index < scene->unk204) {
            MI_CpuCopyBytes(&scene->unk208[index].deck, deck, sizeof(DeckCards));
        } else if (index - scene->unk204 < scene->unk1108) {
            func_02012960(deck, func_02012a7c(scene->unk110c[index - scene->unk204]));
        }
    }
    strcpy(data_0209347c[Wireless_IsParent() ? 0 : 1], func_ov022_0227bb2c(row));
    data_0209347a[Wireless_IsParent() ? 0 : 1] = func_ov022_0227bad0(row);
}
