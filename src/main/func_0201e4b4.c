#include "game/wh_messages.h"

extern const char *data_02069594[];

const char *func_0201e4b4(unsigned int code) {
    if (code < 0x17) {
        return data_02069594[code];
    }
    return gWhUnknownName;
}
