typedef struct {
    char unk0[0x20];
} UnkStruct_0206176c;

extern UnkStruct_0206176c data_0206176c[];

UnkStruct_0206176c *func_02019aac(int id) {
    return &data_0206176c[id - 1];
}
