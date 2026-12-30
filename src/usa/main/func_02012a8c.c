#include "../game/main_shared.h"
#include "../game/save.h"

extern char *data_0206810c[];

extern unsigned char func_02007628(int id);
extern int rand(void);

int func_02012a8c(int id, int random) {
    int found[6];
    int levels[2];
    int i;
    int limit = gSave.unk4b8;
    int level = 0;
    int count = 0;
    int last = 0;
    unsigned int j;

    for (i = 0; i <= limit; i++) {
        int value = data_02060030[id - 1].unk4[i];

        if (value != 0 && value != last) {
            last = value;
            level++;
        }
    }
    if (level == 0) {
        level = 1;
    }
    if (limit == 10) {
        levels[0] = 6;
    }
    levels[1] = level;

    i = limit == 10 ? 0 : 1;
    do {
        for (j = 0; j < 0x58; j++) {
            char *name = data_0206810c[j];

            if (id == (name[5] - '0') * 10 + (name[6] - '0') && name[7] - '0' == levels[i]) {
                if (name[8] != '.') {
                    switch (name[9]) {
                    case 'b':
                        if (func_02007628(id) & 2) {
                            found[count++] = j + 1;
                        }
                        break;
                    case 's':
                        if (func_02007628(id) & 1) {
                            found[count++] = j + 1;
                        }
                        break;
                    case 'a':
                        if (func_02007628(id) & 4) {
                            found[count++] = j + 1;
                        }
                        break;
                    }
                } else {
                    found[count++] = j + 1;
                }
            }
        }
        i++;
    } while (i < 2);

    if (random != 0 && count > 1) {
        return found[rand() % count];
    }
    if (count != 0) {
        return found[0];
    }
    return 0;
}
