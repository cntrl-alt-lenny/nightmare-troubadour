#include "game/sound_load.h"
extern unsigned short data_021ac298;
extern SoundLoadRequest data_021acf48;

SoundLoadRequest *func_02031558(int soundId) {
    int i;
    SoundLoadRequest *request;
    SoundLoadRequest *found = 0;

    data_021ac298 = 0;
    if (soundId & 0x1000000) {
        data_021ac298 = 2;
        if (soundId & 0x2000000) {
            data_021ac298 = 1;
        }
    }
    request = &data_021acf48;
    for (i = 31; i >= 0; i--) {
        if (request->id == soundId) {
            request->unk5a++;
            return request;
        }
        if (request->id == 0) {
            found = request;
        }
        request--;
    }
    if (found != 0) {
        found->unk5a = 1;
        found->unkc = 0;
        found->unk5b = 0;
        found->unk14 = 0;
        found->unk10 = 0;
    }
    return found;
}
