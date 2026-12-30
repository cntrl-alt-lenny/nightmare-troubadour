#include <nitro/mi.h>
#include "../game/named_deck.h"
#include "../game/main_shared.h"

extern char data_0209341c[2][0x18];
extern char data_0209341a[2];
extern char *strcpy(char *dst, const char *src);

void func_02011e58(int player, void *destination) {
    char *bytes = destination;

    bytes[0] = data_0209341a[player];
    strcpy(bytes + 1, data_0209341c[player]);
    Copy32(&data_02093460[player], bytes + NAMED_DECK_HEADER_SIZE, sizeof(Main_02094d80));
}
