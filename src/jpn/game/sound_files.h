#ifndef GAME_SOUND_FILES_H_
#define GAME_SOUND_FILES_H_

#include <nitro/fs.h>
#include "../game/sound_archive.h"
#include "../game/sound_handle.h"
#include "../game/library_objects.h"

extern void DisposeCallback(void *memory, void *arc, int file);
extern void FatDisposeCallback(void *memory, int size, void *arc, int unused);
extern void InfoDisposeCallback(void *memory, int size, void *arc, int unused);
extern int LoadSingleWave(SndWaveArc *waveArc, unsigned int index, unsigned int file,
    SndHeap *heap);
extern int LoadSingleWaves(SndWaveArc *waveArc, SndBank *bank, int slot, unsigned int file,
    SndHeap *heap);
extern void *LoadWaveArcTable(unsigned int file, SndHeap *heap, int setAddress);
extern void NNS_SndArcGetFileID(FsFileId *out);
extern unsigned int NNS_SndArcGetFileOffset(unsigned int file);
extern unsigned int NNS_SndArcGetFileSize(unsigned int file);
extern void *NNS_SndArcGetGroupInfo(int idx);
extern void *NNS_SndArcGetSeqArcInfo(int idx);
extern void *NNS_SndArcGetStrmInfo(int idx);
extern void NNS_SndArcInit(SndArc *arc, const char *path, SndHeap *heap, int loadSymbols);
extern int NNS_SndArcPlayerStartSeqArcEx(SndHandle *handle, int playerGroup, int bankNo,
    int priority, int seqArcNo, int index);
extern int NNS_SndArcPlayerStartSeqEx(SndHandle *handle, int playerGroup, int bankNo, int priority,
    int seqNo);
extern int NNS_SndArcReadFile(unsigned int file, void *dst, unsigned int size, int offset);
extern int NNS_SndArcSetup(SndArc *o, SndHeap *ctx, int flag);
extern int NNSi_SndArcLoadBank(int bankNo, unsigned int flags, SndHeap *heap, int setAddress,
    void **out);
extern void *NNSi_SndArcLoadFile(int file, SndHeapDisposeCallback dispose, void *owner,
    int index, SndHeap *heap);
extern int NNSi_SndArcLoadSeq(int sequence, int flags, SndHeap *heap, int setAddress,
    SndSeqFile **out);
extern int NNSi_SndArcLoadWaveArc(int waveArchive, unsigned int flags, SndHeap *heap,
    int setAddress, void **out);
extern void NNSi_SndArcStrmMain(void);
extern void SeqDisposeCallback(void *memory, int size, void *arc, int file);
extern void SingleWaveDisposeCallback(void *memory, int size, void *waveArc, int index);
extern void Snd_DisposeBank(void *memory, int size, void *arc, int file);
extern void Snd_DisposeWaveArchive(void *memory, int size, void *arc, int file);
extern void *Snd_GetOrLoadBank(int file, SndHeap *heap, int setAddress);
extern void *Snd_GetOrLoadSequence(int file, SndHeap *heap, int setAddress);
extern void *Snd_GetOrLoadWaveArchive(int file, SndHeap *heap, int setAddress);
extern void SymbolDisposeCallback(void *memory, int size, void *arc, int unused);
extern void WaveArcTableDisposeCallback(void *memory, int size, void *arc, int file);

#endif /* GAME_SOUND_FILES_H_ */
