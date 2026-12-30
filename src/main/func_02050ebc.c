typedef unsigned short u16;

typedef struct {
    u16 *value;
    int unk4;
} PMiRegisterValue;

typedef struct {
    u16 ready;
    u16 *value;
} PMiRegisterReadRequest;

typedef struct {
    int busy;
    void *callback;
    int unk8;
    int *ledPattern;
} PMiWork;

extern PMiRegisterValue data_021b4de4[];
extern PMiRegisterReadRequest gPMi_RegisterReadRequests[];
extern int gPMi_SleepStartReceived;
extern int gPMi_Command62Received;
extern PMiWork gPmiWork;

extern void PMi_CallCallbackAndUnlock(int result);

void func_02050ebc(int unused, unsigned int word, int error) {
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
        if (data_021b4de4[index].value != 0) {
            *data_021b4de4[index].value = result;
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
