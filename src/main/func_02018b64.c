typedef struct {
    char pad0[0x47c];
    unsigned int unk3c8_0 : 4;
    unsigned int unk3c8_4 : 28;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02018b64(int arg0) {
    func_02019a88()->unk3c8_0 = arg0;
}
