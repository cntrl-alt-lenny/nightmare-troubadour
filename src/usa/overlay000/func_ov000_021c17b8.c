#include "../game/ov000_shared.h"

typedef struct {
    int unk0;
    char *unk4;
    int unk8;
    int unkC;
    int unk10;
} Entry;

extern int func_ov000_021c1bcc(Ov000_021c36e8 *entry, int arg1, int arg2, int arg3);
extern int func_ov000_021c1858(char *a, char *b);
extern void func_ov000_021c1d50(int count);

int func_ov000_021c17b8(Entry *entries) {
    int index = 0;
    int offset = 0;
    int i;

    for (i = 0; i < 2; i++) {
        offset += func_ov000_021c1bcc((Ov000_021c36e8 *)&entries[index], 5, 0, i);
        index += offset;
        if (index == 0) {
            index = 0;
        } else {
            if (func_ov000_021c1858(entries[index].unk4, entries->unk4) == 0) {
                func_ov000_021c1d50(index);
                return 1;
            }
            i--;
        }
    }
    return 1;
}
