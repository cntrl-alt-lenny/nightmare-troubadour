typedef struct {
    char unk0[0x10];
} UnkStruct_02060d1c;

extern UnkStruct_02060d1c data_02060d1c[];

UnkStruct_02060d1c *func_02019ad8(int id) {
    return &data_02060d1c[id - 1];
}
