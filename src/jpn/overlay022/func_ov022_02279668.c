#include <runtime/string.h>
#include <nitro/mi.h>
#include "../game/ov022_shared.h"
#include "../game/shared_scene.h"
#include "game/deck_cards.h"
#include "../game/main_shared.h"

extern int data_020933e0[2];
extern DeckCards data_02095ca0;
extern char data_0209341c[2][0x18];
extern char data_0209341a[2];

extern BOOL Wireless_IsParent(void);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void func_020123b8(DeckCards *deck, u32 seed);
extern int func_02012cfc(void);
extern void *func_02012a34(int index);
extern int func_02012918(DeckCards *deck, const char *path);
extern char *func_ov022_02279928(int row);
extern int func_ov022_022798cc(int row);

void func_ov022_02279668(int row) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;
    DeckCards *deck;
    int index;

    deck = (DeckCards *)&data_02093460[Wireless_IsParent() ? 0 : 1];
    data_020933e0[Wireless_IsParent() ? 0 : 1] = 0;
    if (row == 0) {
        Copy32(&data_02095ca0, deck, sizeof(DeckCards));
    } else if (row == 1) {
        func_020123b8(deck, gSharedState.frame);
        data_020933e0[Wireless_IsParent() ? 0 : 1] = func_02012cfc() + 1;
    } else {
        index = row - 2;
        if (index < scene->unk204) {
            MI_CpuCopyBytes(&scene->unk208[index].deck, deck, sizeof(DeckCards));
        } else if (index - scene->unk204 < scene->unk1108) {
            func_02012918(deck, func_02012a34(scene->unk110c[index - scene->unk204]));
        }
    }
    strcpy(data_0209341c[Wireless_IsParent() ? 0 : 1], func_ov022_02279928(row));
    data_0209341a[Wireless_IsParent() ? 0 : 1] = func_ov022_022798cc(row);
}
