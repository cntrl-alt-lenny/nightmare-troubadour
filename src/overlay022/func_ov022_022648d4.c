#include <runtime/string.h>
#include <nitro/mi.h>
#include "game/ov022_shared.h"
#include "game/shared_scene.h"
#include "game/deck_cards.h"
#include "game/main_shared.h"

extern Main_02094d80 data_02094d80[2];
extern int data_02094d00[2];
extern DeckCards data_020975c0;
extern char data_02094d3c[2][0x18];
extern char data_02094d3a[2];

extern BOOL Wireless_IsParent(void);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void func_020125c0(DeckCards *deck, u32 seed);
extern int func_02012f04(void);
extern void *func_02012c3c(int index);
extern int func_02012b20(DeckCards *deck, const char *path);
extern char *func_ov022_02264b94(int row);
extern int func_ov022_02264b38(int row);

void func_ov022_022648d4(int row) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    DeckCards *deck;
    int index;

    deck = (DeckCards *)&data_02094d80[Wireless_IsParent() ? 0 : 1];
    data_02094d00[Wireless_IsParent() ? 0 : 1] = 0;
    if (row == 0) {
        Copy32(&data_020975c0, deck, sizeof(DeckCards));
    } else if (row == 1) {
        func_020125c0(deck, gSharedState.frame);
        data_02094d00[Wireless_IsParent() ? 0 : 1] = func_02012f04() + 1;
    } else {
        index = row - 2;
        if (index < scene->unk204) {
            MI_CpuCopyBytes(&scene->unk208[index].deck, deck, sizeof(DeckCards));
        } else if (index - scene->unk204 < scene->unk1108) {
            func_02012b20(deck, func_02012c3c(scene->unk110c[index - scene->unk204]));
        }
    }
    strcpy(data_02094d3c[Wireless_IsParent() ? 0 : 1], func_ov022_02264b94(row));
    data_02094d3a[Wireless_IsParent() ? 0 : 1] = func_ov022_02264b38(row);
}
