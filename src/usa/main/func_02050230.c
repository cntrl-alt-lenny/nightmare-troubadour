#include "../game/power.h"

typedef unsigned short u16;

typedef struct {
    u16 *value;
    int unk4;
} PMiRegisterValue;

extern PMiRegisterValue data_021b2d44[];

void func_02050230(int unused, void *payload, int error) {
    unsigned int word = (unsigned int)payload;
    u16 command;
    u16 result;

    if (error != 0) {
        PMi_CallCallbackAndUnlock(2);
        return;
    }
    command = (word & 0x7f00) >> 8;
    result = word & 0xff;
    if (command >= 0x70 && command <= 0x73) {
        int index = command - 0x70;

        result = (u16)(result & 0xff);
        if (data_021b2d44[index].value != 0) {
            *data_021b2d44[index].value = result;
        }
        gPMi_RegisterReadRequests[index].ready = 1;
        result = 0;
    } else if (command == 0x60) {
        gPMi_SleepStartReceived = 1;
    } else if (command == 0x62) {
        gPMi_Command62Received = 1;
    } else if (command == 0x67) {
        if (gPmiWork.ledPattern != 0) {
            *gPmiWork.ledPattern = result;
        }
        result = 0;
    }
    PMi_CallCallbackAndUnlock(result);
}
