#include "../game/sound_files.h"

/* The file ID of the current archive file itself. */
void NNS_SndArcGetFileID(FsFileId *out) {
    *out = gSndArcCurrent->fileId;
}
