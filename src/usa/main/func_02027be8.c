#include "../game/card_data.h"

extern const char data_02068f34[];
extern const char data_02068f48[];
extern const char data_02068f5c[];
extern const char data_02068f70[];
extern const char data_02068f88[];
extern const char data_02068f9c[];
extern const char data_02068fb0[];
extern const char data_02068fc4[];
extern const char data_02068fd8[];

extern void func_02027a2c(void);
extern void *func_02006cbc(const char *path, int mode);

void func_02027be8(int language) {
    func_02027a2c();
    gCardData->cards = func_02006cbc(data_02068f34, 4);
    gCardData->unk34 = func_02006cbc(data_02068f48, 4);
    gCardData->indices = func_02006cbc(data_02068f5c, 4);
    gCardData->unk2c = func_02006cbc(data_02068f70, 4);
    if (language < 0) {
        return;
    }
    gCardData->unk00 = language;
    gCardData->offsets = func_02006cbc(data_02068f88, 4);
    gCardData->names = func_02006cbc(data_02068f9c, 4);
    gCardData->sortOrder = func_02006cbc(data_02068fb0, 4);
    gCardData->dialogOffsets = func_02006cbc(data_02068fc4, 4);
    gCardData->dialog = func_02006cbc(data_02068fd8, 4);
}
