typedef struct {
    unsigned char unk0;
    unsigned char unk1;
    unsigned short unk2;
    unsigned short unk4;
    unsigned char unk6;
    unsigned char unk7;
} Unk021ab734;

typedef struct Block Block;
typedef struct LoadRequest LoadRequest;
typedef struct StreamPlayer StreamPlayer;

extern Unk021ab734 *data_021ab734;
extern int *data_021ac2ac;
extern Block **data_021ac2a8;
extern unsigned int func_0202f68c(unsigned int id);
extern LoadRequest *func_02031558(int soundId);
extern void func_020313ac(LoadRequest *request);
extern int Sound_LoadSequence(LoadRequest *request, int seqNo, int flags);
extern int Sound_LoadBank(LoadRequest *request, int bankNo, int flags);
extern StreamPlayer *func_0203169c(int idx);
extern int func_02030ba4(void *player, int soundNo, int flags);
extern int Sound_LoadGroup(LoadRequest *request, int groupNo, int flags);
extern int Sound_LoadSequenceArchive(LoadRequest *request, int seqArcNo, int flags);
extern int func_020306b8(LoadRequest *request, int flags);
extern int func_0202cb2c(int id, int wantSize);
extern int func_020311e8(LoadRequest *request, unsigned int id, int flags);
extern void func_02030230(LoadRequest *request, int soundId, int flags);
extern void func_0202f798(LoadRequest *request);

LoadRequest *func_0202fe60(unsigned int soundId, int flags, int player) {
    Unk021ab734 *def;
    int ok;
    LoadRequest *request;

    def = &data_021ab734[soundId & 0xffff];
    soundId = func_0202f68c(soundId);
    request = func_02031558(soundId);
    if (request != 0) {
        func_020313ac(request);
        ok = 0;
        switch ((soundId >> 20) & 0xf) {
        case 1:
            ok = Sound_LoadSequence(request, def->unk2, flags);
            break;
        case 8:
            ok = Sound_LoadBank(request, def->unk2, flags);
            break;
        case 4:
            ok = func_02030ba4(func_0203169c(player), soundId & 0xffff, flags);
            break;
        case 2:
            ok = 1;
            break;
        case 10:
            ok = Sound_LoadGroup(request, def->unk2, flags);
            break;
        case 3:
        case 11:
            ok = Sound_LoadSequenceArchive(request, def->unk2, flags);
            if (ok != 0) {
                ok = Sound_LoadBank(request, def->unk4, flags);
            }
            break;
        }
        if (ok != 0) {
            if ((flags & 0x8000) && func_020306b8(request, 0x8000) < 0) {
                ok = 0;
            } else if (func_0202cb2c(soundId, 1) > 0) {
                ok = func_020311e8(request, (soundId & 0xffff) | 0x8c00000, flags) != 0;
            }
        }
        if (ok != 0) {
            func_02030230(request, soundId, flags);
        } else {
            func_0202f798(request);
            request = 0;
        }
    }
    data_021ac2ac = 0;
    data_021ac2a8 = 0;
    return request;
}
