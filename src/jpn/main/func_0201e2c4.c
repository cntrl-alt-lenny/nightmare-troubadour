#include "../game/wh_messages.h"

extern const char *data_02068914[];

const char *func_0201e2c4(unsigned int code) {
    if (code < 0x17) {
        return data_02068914[code];
    }
    return gWhUnknownName;
}
