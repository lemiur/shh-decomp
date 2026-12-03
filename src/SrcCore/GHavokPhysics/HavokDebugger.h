#ifndef HAVOKDEBUGGER_H
#define HAVOKDEBUGGER_H

class hkpWorld;
class hkpShape;
class hkpPhysicsContext;
class hkVisualDebugger;
struct TConsoleDebugDisplay;

namespace physics
{

struct TCollisionRep;

struct TRenderPrim
{
	hkpShape* m_shape;
	const TCollisionRep* m_rep;
	float m_distFromCamera;
};

struct TVisualDebugger
{
	TVisualDebugger(hkpWorld* world);
	~TVisualDebugger();
	void BeginFrame();
	void EndFrame(float elapsed);
	void Render(int flags);
	void RenderCtrlF1Style();

private:
	hkpWorld* m_world;
	hkpPhysicsContext* m_physicsContext;
	hkVisualDebugger* m_debugger;
};

TConsoleDebugDisplay* CreateMemoryDebugDisplay();

}

#endif
