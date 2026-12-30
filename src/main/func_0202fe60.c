#include "game/sound_load.h"
typedef struct SoundStreamPlayer SoundStreamPlayer;

extern unsigned int *data_021ac2ac;
extern SoundBlock **data_021ac2a8;
extern unsigned int func_0202f68c(unsigned int id);
extern SoundLoadRequest *func_02031558(int soundId);
extern void func_020313ac(SoundLoadRequest *request);
extern int Sound_LoadSequence(SoundLoadRequest *request, int seqNo, int flags);
extern int Sound_LoadBank(SoundLoadRequest *request, int bankNo, int flags);
extern SoundStreamPlayer *func_0203169c(int idx);
extern int func_02030ba4(void *player, int soundNo, int flags);
extern int Sound_LoadSequenceArchive(SoundLoadRequest *request, int seqArcNo, int flags);
extern int func_020306b8(SoundLoadRequest *request, int flags);
extern int func_0202cb2c(int id, int wantSize);
extern void func_02030230(SoundLoadRequest *request, int soundId, int flags);
extern void func_0202f798(SoundLoadRequest *request);

SoundLoadRequest *func_0202fe60(unsigned int soundId, int flags, int player) {
    Unk021ab734 *def;
    int ok;
    SoundLoadRequest *request;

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
