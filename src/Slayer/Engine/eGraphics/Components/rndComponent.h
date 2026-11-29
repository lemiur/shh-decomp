#ifndef RNDCOMPONENT_H
#define RNDCOMPONENT_H

struct TRndCamera;
struct TRndComponent
{
	int m_priority;
	bool m_bRegisted;
	TRndComponent* m_prev;
	TRndComponent* m_next;
	TRndComponent() : m_priority(0), m_bRegisted(false), m_prev(0), m_next(0) {}
	virtual bool Init() = 0;
	virtual bool Tick(const float, TRndCamera*) = 0;
	virtual bool ShutDown() = 0;
	virtual bool Render(TRndCamera*) = 0;
	virtual void OnMapUnload() {}
	virtual void OnMapLoad() {}
};

struct TRndComponent;
struct TRndCamera;
struct TRndComponentManager
{
private:
	static TRndComponent* m_component;
public:
	static bool Register(TRndComponent* component, int Priority);
	static bool Remove(TRndComponent* component);
	static bool Init();
	static bool ShutDown();
	static void OnMapUnload();
	static bool Tick(const float elapseTime, TRndCamera* camera);
	static bool Render(TRndCamera* camera);
};

#endif
