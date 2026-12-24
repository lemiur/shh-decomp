#include "RenderAPI.h"
#include "rndComponent.h"
#include <exception>
// GLOBAL: SHH 0x11e8a97c
TRndComponent* TRndComponentManager::m_component;










// Takes a component off the list, so that it is no longer updated or drawn. Returns false only for NULL; a
// component that is not in the list is ignored. One that was added between two others stays in the list,
// because Register() leaves its previous link empty.
bool TRndComponentManager::Remove(TRndComponent* component) // FUNCTION: SHH 0x1117cc00
{
	if (!component)
		return false;

	TRndComponent* p = m_component;
	while (p)
	{
		if (p == component)
			break;
		p = p->m_next;
	}

	if (p)
	{
		if (p == m_component)
			m_component = m_component->m_next;
		else
		{
			TRndComponent* pPrevious = p->m_prev;
			TRndComponent* pSuccessor = p->m_next;
			if (pPrevious)
				pPrevious->m_next = pSuccessor;
			if (pSuccessor)
				pSuccessor->m_prev = pPrevious;
		}
		component->m_bRegisted = false;
	}

	return true;





}
// Adds a component to the list, highest priority first. False if it is NULL or already registered.
bool TRndComponentManager::Register(TRndComponent* component, int Priority) // FUNCTION: SHH 0x1117cca0
{
	if (!component)
		return false;

	if (component->m_bRegisted)
		return false;

	component->m_prev = 0;
	component->m_next = 0;
	component->m_priority = Priority;

	if (!m_component)
		m_component = component;
	else
	{
		TRndComponent* next = m_component;
		TRndComponent* last = m_component;
		while (next)
		{
			last = next;
			if (next->m_priority >= Priority)
				next = next->m_next;
			else
				break;
		}

		if (next)
		{
			if (next == m_component)
			{
				m_component = component;
				component->m_next = next;
				next->m_prev = m_component;
			}
			else
			{
				TRndComponent* prev = next->m_prev;
				// The retail insertion leaves component->m_prev clear in this branch.
				prev->m_next = component;
				component->m_next = next;
				next->m_prev = component;
			}
		}
		else
		{
			last->m_next = component;
			component->m_prev = last;
		}
	}

	component->m_bRegisted = true;
	return true;


}

// Starts with an empty list. Components register themselves later. Always returns true.
bool TRndComponentManager::Init() // FUNCTION: SHH 0x1117cdb0
{
	m_component = 0;
	return true;

}

// Updates every registered component, in order of priority. Failures are ignored.
bool TRndComponentManager::Tick(const float elapseTime, TRndCamera* camera) // FUNCTION: SHH 0x1117cdd0
{
	TRndComponent* p = m_component;
	while (p)
	{
		p->Tick(elapseTime, camera);
		p = p->m_next;
	}
	return true;


}
// Shuts down every registered component and empties the list.
bool TRndComponentManager::ShutDown() // FUNCTION: SHH 0x1117ce10
{
	TRndComponent* p = m_component;
	while (p)
	{
		p->ShutDown();
		p = p->m_next;
	}
	m_component = 0;
	return true;



}
// Tells every registered component to release what belongs to the level that is being unloaded.
void TRndComponentManager::OnMapUnload() // FUNCTION: SHH 0x1117ce50
{
	TRndComponent* p = m_component;
	while (p)
	{
		p->OnMapUnload();
		p = p->m_next;
	}

}
// Draws every registered component as seen by the camera, in order of priority.
bool TRndComponentManager::Render(TRndCamera* camera) // FUNCTION: SHH 0x1117ce80
{
	TRndComponent* p = m_component;
	while (p)
	{
		p->Render(camera);
		p = p->m_next;
	}
	return true;


}
