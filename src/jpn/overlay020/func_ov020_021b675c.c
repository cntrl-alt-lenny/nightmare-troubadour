#include "../game/ov020_list.h"
#include "../game/ov020_list_entries.h"

extern int func_ov020_02255098(int kind, int a, int b, int c);

void func_ov020_021b675c(int text, int first, int second, int third, int fourth, u32 flags) {
    int values[4] = {first, second, third, fourth};
    int i;

    gOv020_CardList.count = 0;
    for (i = 0; i < 4; i++) {
        if (values[i] == 0) {
            break;
        }
        gOv020_CardListCards[i].id = values[i];
        gOv020_CardListCards[i].marked = (flags >> i) & 1;
        gOv020_CardList.count++;
    }
    gOv020_CardList.chosen = 0;
    func_ov020_02255098(0x31, 3, text, 0);
}
