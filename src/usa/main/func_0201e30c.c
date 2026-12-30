#include "../game/wh_messages.h"

extern const char *data_02068954[];

const char *func_0201e30c(unsigned int code) {
    if (code < 0x17) {
        return data_02068954[code];
    }
    return gWhUnknownName;
}
