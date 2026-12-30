typedef unsigned char u8;

typedef struct {
    char pad0[0x4b8];
    int unk4b8;
} Struct_02096fa8;

typedef struct {
    char pad0[4];
    u8 unk4[12];
} UnkStruct_02060d1c;

extern Struct_02096fa8 data_02096fa8;
extern UnkStruct_02060d1c data_02060d1c[];
extern char *data_02068d4c[];

extern unsigned char func_02007704(int id);
extern int rand(void);

int func_02012c4c(int id, int random) {
    int found[6];
    int levels[2];
    int i;
    int limit = data_02096fa8.unk4b8;
    int level = 0;
    int count = 0;
    int last = 0;
    unsigned int j;

    for (i = 0; i <= limit; i++) {
        int value = data_02060d1c[id - 1].unk4[i];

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
            char *name = data_02068d4c[j];

            if (id == (name[5] - '0') * 10 + (name[6] - '0') && name[7] - '0' == levels[i]) {
                if (name[8] != '.') {
                    switch (name[9]) {
                    case 'b':
                        if (func_02007704(id) & 2) {
                            found[count++] = j + 1;
                        }
                        break;
                    case 's':
                        if (func_02007704(id) & 1) {
                            found[count++] = j + 1;
                        }
                        break;
                    case 'a':
                        if (func_02007704(id) & 4) {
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
