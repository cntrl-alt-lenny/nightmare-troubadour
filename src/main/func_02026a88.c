typedef struct {
    int unk0;
    int unk4;
} UnkOffsets_021ab294;

typedef struct {
    UnkOffsets_021ab294 *unk0;
    char *unk4;
    char *unk8;
} UnkStruct_021ab294;

extern UnkStruct_021ab294 *data_021ab294;

char *func_02026a88(int index) {
    UnkStruct_021ab294 *files = data_021ab294;

    return files->unk8 + files->unk0[index].unk4;
}
