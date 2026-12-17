#pragma once

#include "PluginInterface.h"

#pragma pack(push, 1)
typedef struct {
	char magic[4];
	unsigned long size;
	char fmtName[4];
} rifxChunk; // 12

typedef struct {
	char id[4];
	unsigned long subChunk1Size;
	unsigned short audioFormat;
	unsigned short numChannels;
	unsigned long sampleRate;
	unsigned long byteRate;
	unsigned short blockAlign;
	unsigned short bitsPerSample;
} fmtSubChunk; // 24

typedef struct {
	char id[4];
	unsigned long size;
} dataSubChunkHeader; // 8
#pragma pack(pop)

extern dataSubChunkHeader* data(wchar_t* const*);