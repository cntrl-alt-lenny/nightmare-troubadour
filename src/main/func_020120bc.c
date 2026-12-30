#include <nitro/mi.h>
#include "game/named_deck.h"
#include "game/main_shared.h"

extern char data_02094d3c[2][0x18];
extern char data_02094d3a[2];
extern char *strcpy(char *dst, const char *src);

void func_020120bc(int player, const void *source) {
    const u8 *bytes = source;

    data_02094d3a[player] = bytes[0];
    strcpy(data_02094d3c[player], (const char *)bytes + 1);
    Copy32(bytes + NAMED_DECK_HEADER_SIZE, &data_02094d80[player], sizeof(Main_02094d80));
}
