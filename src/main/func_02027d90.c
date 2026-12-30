#include "game/card_data.h"

extern const char data_02069b74[];
extern const char data_02069b88[];
extern const char data_02069b9c[];
extern const char data_02069bb0[];
extern const char data_02069bc8[];
extern const char data_02069bdc[];
extern const char data_02069bf0[];
extern const char data_02069c04[];
extern const char data_02069c18[];

extern void func_02027bd4(void);
extern void *func_02006d98(const char *path, int mode);

void func_02027d90(int language) {
    func_02027bd4();
    gCardData->cards = func_02006d98(data_02069b74, 4);
    gCardData->unk34 = func_02006d98(data_02069b88, 4);
    gCardData->indices = func_02006d98(data_02069b9c, 4);
    gCardData->unk2c = func_02006d98(data_02069bb0, 4);
    if (language < 0) {
        return;
    }
    gCardData->unk00 = language;
    gCardData->offsets = func_02006d98(data_02069bc8, 4);
    gCardData->names = func_02006d98(data_02069bdc, 4);
    gCardData->sortOrder = func_02006d98(data_02069bf0, 4);
    gCardData->dialogOffsets = func_02006d98(data_02069c04, 4);
    gCardData->dialog = func_02006d98(data_02069c18, 4);
}
