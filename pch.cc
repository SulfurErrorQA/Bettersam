#include "pch.h"

fmtSubChunk fmt(void) {
	return fmtSubChunk{
		{'f', 'm', 't', ' '},
		_byteswap_ulong(16UL),
		_byteswap_ushort(3U),
		_byteswap_ushort(2U),
		_byteswap_ulong(8000UL),
		_byteswap_ulong(8000UL * 8UL),
		_byteswap_ushort(8U),
		_byteswap_ushort(32U)
	};
}

rifxChunk rifx(unsigned long seconds) {
	return rifxChunk{
		{'R', 'I', 'F', 'X'},
		_byteswap_ulong(36UL + 8000UL * 8UL * seconds),
		{ 'W', 'A', 'V', 'E' }
	};
}

dataSubChunkHeader* data(wchar_t* const* arg) {
	return NULL;
}