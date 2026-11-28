#ifndef TSOUNDAPI_H
#define TSOUNDAPI_H

// Partial: only the members this tree calls so far; the layout (X360: 0x... bytes) is not declared.
struct TSoundAPI {
	static TSoundAPI* GetSingleton();
	void SetMasterVolume(const float volume);
};

#endif
