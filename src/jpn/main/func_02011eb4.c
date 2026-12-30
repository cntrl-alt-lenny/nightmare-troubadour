#include <nitro/mi.h>
#include "../game/named_deck.h"
#include "../game/main_shared.h"

extern char data_0209341c[2][0x18];
extern char data_0209341a[2];
extern char *strcpy(char *dst, const char *src);

void func_02011eb4(int player, const void *source) {
    const u8 *bytes = source;

    data_0209341a[player] = bytes[0];
    strcpy(data_0209341c[player], (const char *)bytes + 1);
    Copy32(bytes + NAMED_DECK_HEADER_SIZE, &data_02093460[player], sizeof(Main_02094d80));
}
