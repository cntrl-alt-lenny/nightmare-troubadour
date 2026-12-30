typedef unsigned char u8;

typedef struct {
    char pad0[4];
    u8 unk4[12];
} UnkStruct_02060d1c;

extern char *data_02068d4c[];
extern UnkStruct_02060d1c data_02060d1c[];
extern u8 data_02060d20[][16];

int func_02012e1c(int index) {
    char *name = data_02068d4c[index];
    int id = (name[5] - '0') * 10 + (name[6] - '0');
    int i;
    int count = name[7] - '0';
    int last = 0;

    for (i = 0; i < 11; i++) {
        int value = data_02060d1c[id - 1].unk4[i];

        if (value != 0 && value != last) {
            last = value;
            if (--count == 0) {
                break;
            }
        }
    }
    if (i > 10) {
        i = 10;
    }
    return data_02060d20[id - 1][i];
}
