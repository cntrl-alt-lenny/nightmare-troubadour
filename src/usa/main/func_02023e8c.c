typedef struct {
    char pad0[0xce];
    unsigned short unkce_0 : 3;
    unsigned short unkce_3 : 1;
    unsigned short unkce_4 : 12;
} UnkStruct_02024034;

void func_02023e8c(void *arg) {
    UnkStruct_02024034 *background = arg;

    background->unkce_3 = 0;
}
