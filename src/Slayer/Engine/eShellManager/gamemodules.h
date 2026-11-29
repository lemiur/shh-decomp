#ifndef GAMEMODULES_H
#define GAMEMODULES_H

namespace GAMEMODULES
{
	void GameInitInput(float& elapse, unsigned int& flags);
	void GameInitNetwork(float& elapse, unsigned int& flags);
	void GameUnInitNetwork(float& elapse, unsigned int& flags);
	void GameInitLoadingScreen(float& elapse, unsigned int& flags);
	void GameInitResourceManager(float& elapse, unsigned int& flags);
	void GameUnInitResourceManager(float& elapse, unsigned int& flags);
	void GameInitPackMode(float& elapse, unsigned int& flags);
	void GameInitStreamManager(float& elapse, unsigned int& flags);
	void GameUnInitStreamManager(float& elapse, unsigned int& flags);
	void GameInitFileSystem(float& elapse, unsigned int& flags);
	void GameInitResolution(float& elapse, unsigned int& flags);
	void GameUnInitResolution(float& elapse, unsigned int& flags);
	void GameInitConsole(float& elapse, unsigned int& flags);
	void GameInitSystemComponent(float& elapse, unsigned int& flags);
	void GameUnInitSystemComponent(float& elapse, unsigned int& flags);
	void GameInitFirstMap(float& elapse, unsigned int& flags);
	void GameUpdateResourceManager(float& elapse, unsigned int& flags);
	void GameUpdateStreaming(float& elapse, unsigned int& flags);
	void GameUpdateInput(float& elapse, unsigned int& flags);
	void GameUpdateConsole(float& elapse, unsigned int& flags);
	void GameUpdateDisplay(float& elapse, unsigned int& flags);
	void GameInitMapSequence(float& elapse, unsigned int& flags);
	void GameInitString(float& elapse, unsigned int& flags);
	void GameUnInitString(float& elapse, unsigned int& flags);
	void GameInitWeatherSystem(float& elapse, unsigned int& flags);
	void GameUnInitWeatherSystem(float& elapse, unsigned int& flags);
}

extern bool g_ShuttingDown;
extern int g_SelectedLanguage;

#endif
