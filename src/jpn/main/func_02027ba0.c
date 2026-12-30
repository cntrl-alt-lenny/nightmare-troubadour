#include "../game/card_data.h"

extern const char data_02068ef4[];
extern const char data_02068f08[];
extern const char data_02068f1c[];
extern const char data_02068f30[];
extern const char data_02068f48[];
extern const char data_02068f5c[];
extern const char data_02068f70[];
extern const char data_02068f84[];
extern const char data_02068f98[];

extern void func_020279e4(void);
extern void *func_02006c8c(const char *path, int mode);

void func_02027ba0(int language) {
    func_020279e4();
    gCardData->cards = func_02006c8c(data_02068ef4, 4);
    gCardData->unk34 = func_02006c8c(data_02068f08, 4);
    gCardData->indices = func_02006c8c(data_02068f1c, 4);
    gCardData->unk2c = func_02006c8c(data_02068f30, 4);
    if (language < 0) {
        return;
    }
    gCardData->unk00 = language;
    gCardData->offsets = func_02006c8c(data_02068f48, 4);
    gCardData->names = func_02006c8c(data_02068f5c, 4);
    gCardData->sortOrder = func_02006c8c(data_02068f70, 4);
    gCardData->dialogOffsets = func_02006c8c(data_02068f84, 4);
    gCardData->dialog = func_02006c8c(data_02068f98, 4);
}
