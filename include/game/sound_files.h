#ifndef GAME_SOUND_FILES_H_
#define GAME_SOUND_FILES_H_

#include "game/library_objects.h"

/* Read sound archives and load sequences, banks and wave data. */

extern void DisposeCallback(void *memory, int arc, int file);
extern int LoadSingleWave(SndWaveArc *waveArc, unsigned int index, unsigned int file,
    SndHeap *heap);
extern int LoadSingleWaves(SndWaveArc *waveArc, SndBank *bank, int slot, unsigned int file,
    SndHeap *heap);
extern void *LoadWaveArcTable(unsigned int file, SndHeap *heap, int setAddress);
extern unsigned int NNS_SndArcGetFileSize(unsigned int file);
extern void *NNS_SndArcGetGroupInfo(int idx);
extern void *NNS_SndArcGetSeqArcInfo(int idx);
extern int NNS_SndArcPlayerStartSeqArcEx(SndHandle *handle, int playerGroup, int bankNo,
    int priority, int seqArcNo, int index);
extern int NNS_SndArcPlayerStartSeqEx(SndHandle *handle, int playerGroup, int bankNo, int priority,
    int seqNo);
extern int NNS_SndArcReadFile(unsigned int file, void *dst, unsigned int size, int offset);
extern int NNSi_SndArcLoadBank(int bankNo, unsigned int flags, SndHeap *heap, int setAddress,
    void **out);
extern void *NNSi_SndArcLoadFile(int file, SndHeapDisposeCallback dispose, int disposeArg1,
    int disposeArg2, SndHeap *heap);
extern int NNSi_SndArcLoadSeq(int sequence, int flags, SndHeap *heap, int setAddress,
    SndSeqFile **out);
extern int NNSi_SndArcLoadWaveArc(int waveArchive, unsigned int flags, SndHeap *heap,
    int setAddress, void **out);
extern void NNSi_SndArcStrmMain(void);
extern void SeqDisposeCallback(void *memory, int size, int arc, int file);
extern void SingleWaveDisposeCallback(void *memory, int size, int waveArc, int index);
extern void Snd_DisposeBank(void *memory, int size, int arc, int file);
extern void Snd_DisposeWaveArchive(void *memory, int size, int arc, int file);
extern void *Snd_GetOrLoadBank(int file, SndHeap *heap, int setAddress);
extern void *Snd_GetOrLoadSequence(int file, SndHeap *heap, int setAddress);
extern void *Snd_GetOrLoadWaveArchive(int file, SndHeap *heap, int setAddress);
extern void WaveArcTableDisposeCallback(void *memory, int size, int arc, int file);

#endif /* GAME_SOUND_FILES_H_ */
