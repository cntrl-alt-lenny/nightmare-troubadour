#include <nitro/mi.h>
#include "game/named_deck.h"
#include "game/main_shared.h"

extern char data_02094d3c[2][0x18];
extern char data_02094d3a[2];
extern char *strcpy(char *dst, const char *src);

void func_02012060(int player, void *destination) {
    char *bytes = destination;

    bytes[0] = data_02094d3a[player];
    strcpy(bytes + 1, data_02094d3c[player]);
    Copy32(&data_02094d80[player], bytes + NAMED_DECK_HEADER_SIZE, sizeof(Main_02094d80));
}
