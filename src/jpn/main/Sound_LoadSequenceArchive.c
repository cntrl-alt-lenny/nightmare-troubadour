#include "../game/sound_files.h"
#include "../game/sound.h"

extern void *func_02030604(int fileId, int type, int flags);

/* Loads a sequence archive's file. request is not used. Returns 0 on failure. */
int Sound_LoadSequenceArchive(SoundLoadRequest *request, int seqArcNo, int flags) {
    SoundSeqArcInfo *info = NNS_SndArcGetSeqArcInfo(seqArcNo);

    if (info == 0) {
        return 0;
    }
    return func_02030604(info->fileId, SOUND_BLOCK_TYPE_SEQARC, flags) != 0;
}
