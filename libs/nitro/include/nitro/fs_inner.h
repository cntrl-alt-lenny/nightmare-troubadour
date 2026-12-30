/* nitro/fs_inner.h: the command queue of the file system.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_FS_INNER_H_
#define NITRO_FS_INNER_H_

#ifdef __cplusplus
extern "C" {
#endif

struct FsFile;
int FSi_SendCommand(struct FsFile *file, int command);
int FSi_TranslateCommand(struct FsFile *file, int command);
void FSi_ReleaseCommand(struct FsFile *file, int result);

#ifdef __cplusplus
}
#endif

#endif
