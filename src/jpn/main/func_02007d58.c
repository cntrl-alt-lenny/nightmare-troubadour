#include "../game/named_deck.h"
#include "../game/save.h"

extern int data_0209363c[];

extern int func_02007998(int group, int index, NamedDeck *request);

void func_02007d58(void) {
    NamedDeck request;
    int group;
    int i;
    int *mask = data_0209363c;

    for (group = 0; group < 2; group++, mask++) {
        switch (group) {
        case 0:
            *mask = 0;
            for (i = 0; i < 15; i++) {
                if (func_02007998(group, i, &request)) {
                    *mask |= 1 << i;
                }
            }
            break;
        case 1:
            *mask = gSave.unk700;
            break;
        }
    }
}
