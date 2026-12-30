typedef struct {
    char pad0[0x898];
    signed char unk898;
} Ov016Work;

extern Ov016Work data_ov016_02269080;

int func_ov016_02260300(void) {
    switch (data_ov016_02269080.unk898) {
    case 0:
        return 4;
    case 1:
        return 3;
    case 2:
        return 5;
    case 3:
        return 7;
    }
    return 0;
}
