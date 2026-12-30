typedef struct {
    char unk0[0x100];
} UnkRequest;

typedef struct {
    char pad0[0x700];
    int unk700;
} Struct_02096fa8;

extern int data_02094f5c[];
extern Struct_02096fa8 data_02096fa8;

extern int func_02007aa4(int group, int index, UnkRequest *request);

void func_02007e64(void) {
    UnkRequest request;
    int group;
    int i;
    int *mask = data_02094f5c;

    for (group = 0; group < 2; group++, mask++) {
        switch (group) {
        case 0:
            *mask = 0;
            for (i = 0; i < 15; i++) {
                if (func_02007aa4(group, i, &request)) {
                    *mask |= 1 << i;
                }
            }
            break;
        case 1:
            *mask = data_02096fa8.unk700;
            break;
        }
    }
}
