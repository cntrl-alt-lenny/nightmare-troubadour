typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    char pad18[0x42];
    signed char unk5a;
    signed char unk5b;
} LoadRequest;

extern unsigned short data_021ac298;
extern LoadRequest data_021acf48;

LoadRequest *func_02031558(int soundId) {
    int i;
    LoadRequest *request;
    LoadRequest *found = 0;

    data_021ac298 = 0;
    if (soundId & 0x1000000) {
        data_021ac298 = 2;
        if (soundId & 0x2000000) {
            data_021ac298 = 1;
        }
    }
    request = &data_021acf48;
    for (i = 31; i >= 0; i--) {
        if (request->unk4 == soundId) {
            request->unk5a++;
            return request;
        }
        if (request->unk4 == 0) {
            found = request;
        }
        request--;
    }
    if (found != 0) {
        found->unk5a = 1;
        found->unkc = 0;
        found->unk5b = 0;
        found->unk14 = 0;
        found->unk10 = 0;
    }
    return found;
}
