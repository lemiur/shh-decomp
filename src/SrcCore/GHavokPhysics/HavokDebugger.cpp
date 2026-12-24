#include "HavokDebugger.h"
#include "StdDynArray.hpp"
#include "StdHash.h"
#include "StdMemory.h"
#include "GPhysicsData.h"
#include "HavokPhantom.h"
#include "HavokPhysicsManager.h"
#include "HavokWorld.h"
#include "HavokRigidBodyApi.h"
#include "HavokRigidBody.h"
#include "HavokCollisionSystem.h"
#include "HavokCharacterPhysics.h"
#include "../../Slayer/Tools/HavokTools/HavokFactory.h"
#include "../../Slayer/Engine/eShellManager/console/consolewindows.h"
#include "input.h"
#include "../GCore/GObjects/GO.h"
#include "../GCore/GObjects/IObject.h"
#include "../../Slayer/Tools/HavokTools/HavokSystemApi.h"
#include "StdMem_Track.h"
#include "HavokCharacterProxyApi.h"
#include "HavokShapeClasses.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
inline hkMonitorStream& hkMonitorStream::getInstance() { return *hkMonitorStream__m_instance.getData(); }
namespace physics
{
bool SaveWorldSnapshot(const char* filename, bool binary) // FUNCTION: SHH 0x10f87030
{
	hkOstream out(filename);
	return hkpHavokSnapshot::save(TPhysicsManager::Instance()->GetWorld()->GetHavokWorld(), out.getStreamWriter(), binary, NULL, false);
}
// Starts the server that lets Havok's Visual Debugger tool watch this world, on port 25001.
TVisualDebugger::TVisualDebugger(hkpWorld* world) : m_world(world) // FUNCTION: SHH 0x10f87110
{
	Mem_PushCategory("Havok_VisualDebugger", MEMORYGROUP_PROGRAMMING);
	m_physicsContext = factory::InstantiateHavokClass<hkpPhysicsContext>();
	hkpPhysicsContext::registerAllPhysicsProcesses();
	m_physicsContext->addWorld(world);
	hkArray<hkProcessContext*> contexts;
	contexts.pushBack(m_physicsContext);
	hkMonitorStream::getInstance().resize(2 * 1024 * 1024);
	hkMonitorStream::getInstance().reset();
	m_debugger = factory::InstantiateHavokClass<hkVisualDebugger>(contexts);
	m_debugger->addDefaultProcess("Phantom");
	m_debugger->serve(25001);
	Mem_PopCategory("Havok_VisualDebugger");
}

void RenderShape(const TMatrix4& tm, const hkpShape* shape, const TRGBA& color, bool wireframe, bool drawOrigin);









































































// Stops the Visual Debugger server and releases its physics context.
TVisualDebugger::~TVisualDebugger() // FUNCTION: SHH 0x10f87250
{

	if (m_debugger)
		m_debugger->removeReference();
	m_debugger = 0;


	if (m_physicsContext)
		m_physicsContext->removeReference();
	m_physicsContext = 0;


}

// Does nothing; all the work is done at the end of the frame.
void TVisualDebugger::BeginFrame() // FUNCTION: SHH 0x10f872a0
{
}

// Converts metres to inches, the game's unit of length.
inline float ToSlayerScalar(float meters)
{
	return meters * METER_TO_INCH;
}
// Sends the game camera and the state of the world to the Visual Debugger.
void TVisualDebugger::EndFrame(float elapsed) // FUNCTION: SHH 0x10f872b0
{
	const TMatrix4& camMtx = TGO::GetCamera()->Mtx_GetWorld();
	hkVector4 from = ToHavokVector(camMtx.rl);
	hkVector4 to = ToHavokVector(camMtx.rl + camMtx.rz * ToSlayerScalar(50.0f));
	hkVector4 up;
	up.set(camMtx.ry.x, camMtx.ry.y, camMtx.ry.z);
	hkSingleton<hkDebugDisplay>::getInstance().updateCamera(from, to, up, 0.5f, 500.0f, 70.0f, "Slayer Camera");
	m_debugger->step(elapsed);
}
static const float RENDER_OFFSET = 0.125f;
void RenderShape(const TMatrix4& transform, const hkpShape* shape, const TRGBA& color, bool wireframe, bool ignoreZ) // FUNCTION: SHH 0x10f87410
{
	hkpShapeType type = shape->getType();
	switch (type)
	{
		case HK_SHAPE_LIST:
		{
			const hkpListShape* shapeList = static_cast<const hkpListShape*>(shape);
			for (int i = 0; i < shapeList->getNumChildShapes(); i++)
			{
				TRGBA RealColor = color;

				PHYSICS_CLASS PhysicsClass = static_cast<PHYSICS_CLASS>(hkpGroupFilter::getLayerFromFilterInfo(shapeList->m_childInfo[i].m_collisionFilterInfo));

				if (PhysicsClass == PHYSICS_CLASS_NONE)
					continue;
				else if (PhysicsClass == PHYSICS_CLASS_COMBATBOUND)
					RealColor.Set(1.0f, 0.5f, 0.2f, 0.5f);
				else if (PhysicsClass == PHYSICS_CLASS_DYNAMICBOUND)
					RealColor.Set(1.0f, 0.2f, 0.5f, 0.5f);

				RenderShape(transform, shapeList->getChildShapeInl(i), RealColor, wireframe, ignoreZ);
			}
			break;
		}
		case HK_SHAPE_TRANSFORM:
		{
			const hkpTransformShape* tmShape = static_cast<const hkpTransformShape*>(shape);
			TMatrix4 tm = ToSlayerTransform(tmShape->getTransform());
			tm = tm * transform;
			RenderShape(tm, tmShape->getChildShape(), color, wireframe, ignoreZ);
			break;
		}
		case HK_SHAPE_CONVEX_TRANSFORM:
		{
			const hkpConvexTransformShape* tmShape = static_cast<const hkpConvexTransformShape*>(shape);
			TMatrix4 tm = ToSlayerTransform(tmShape->getTransform());
			tm = tm * transform;
			RenderShape(tm, tmShape->getChildShape(), color, wireframe, ignoreZ);
			break;
		}
		case HK_SHAPE_CONVEX_TRANSLATE:
		{
			const hkpConvexTranslateShape* tmShape = static_cast<const hkpConvexTranslateShape*>(shape);
			TVector offset = ToSlayerVector(tmShape->getTranslation());
			TMatrix4 tm = transform;
			tm.rl = tm * offset;
			RenderShape(tm, tmShape->getChildShape(), color, wireframe, ignoreZ);
			break;
		}

		case HK_SHAPE_CYLINDER:
		{
			const hkpCylinderShape* cyl = static_cast<const hkpCylinderShape*>(shape);
			TVector ep1 = ToSlayerVector(cyl->getVertex(0));
			TVector ep2 = ToSlayerVector(cyl->getVertex(1));
			TVector wp1 = transform * ep1;
			TVector wp2 = transform * ep2;
			TVector direction = wp2 - wp1;
			TMatrix4 tm;
			tm.ry = direction;

			float height = tm.ry.Normalize();

			if (MAbs((tm.ry ^ g_vY)) > 0.98f)
				tm.rx = g_vZ % tm.ry;
			else
				tm.rx = g_vY % tm.ry;

			tm.rx.Normalize();
			tm.rz = tm.rx % tm.ry;
			tm.rl = wp1;
			TRnd3DPrim::Cylinder(tm, ToSlayerScalar(cyl->getCylinderRadius()) + RENDER_OFFSET, height + RENDER_OFFSET, color, 2, 8, wireframe, ignoreZ, -1);
			break;
		}
		case HK_SHAPE_SPHERE:
		{
			const hkpSphereShape* sphere = static_cast<const hkpSphereShape*>(shape);
			TRnd3DPrim::Sphere(transform.rl, ToSlayerScalar(sphere->getRadius()), color, 6, 6, wireframe, ignoreZ, -1);
			break;
		}
		case HK_SHAPE_BOX:
		{
			const hkpBoxShape* box = static_cast<const hkpBoxShape*>(shape);
			TVector extents = ToSlayerVector(box->getHalfExtents()) * 2.0f;
			TRnd3DPrim::Box(transform, extents.x, extents.y, extents.z, color, wireframe, ignoreZ, -1);
			break;
		}


		case HK_SHAPE_CAPSULE:
		{
			const hkpCapsuleShape* cap = static_cast<const hkpCapsuleShape*>(shape);
			TMatrix4 tm(true);
			TVector ep1 = ToSlayerVector(cap->getVertex(0));
			TVector ep2 = ToSlayerVector(cap->getVertex(1));
			TVector wp1 = transform * ep1;
			TVector wp2 = transform * ep2;
			TRnd3DPrim::Sphere(wp1, ToSlayerScalar(cap->getRadius()), color, 6, 6, wireframe, ignoreZ, -1);
			TRnd3DPrim::Sphere(wp2, ToSlayerScalar(cap->getRadius()), color, 6, 6, wireframe, ignoreZ, -1);

			TVector direction = wp2 - wp1;
			float height = direction.Normalize();
			tm.ry = direction;

			tm.ry.Normalize();

			if (MAbs((tm.ry ^ g_vY)) > 0.98f)
				tm.rx = g_vZ % tm.ry;
			else
				tm.rx = g_vY % tm.ry;

			tm.rx.Normalize();
			tm.rz = tm.rx % tm.ry;
			tm.rl = wp1;

			TRnd3DPrim::Cylinder(tm, ToSlayerScalar(cap->getRadius()) + RENDER_OFFSET, height, color, 2, 8, wireframe, ignoreZ, -1);
			break;
		}
		case HK_SHAPE_MOPP:
		{
			const hkpMoppBvTreeShape* hull = static_cast<const hkpMoppBvTreeShape*>(shape);
			const hkpShapeCollection* pShapeCollection = hull->getShapeCollection();

			__declspec(align(16)) hkpShapeContainer::ShapeBuffer TempBuffer;

			hkpShapeKey ShapeKey = pShapeCollection->getFirstKey();
			while (ShapeKey != HK_INVALID_SHAPE_KEY)
			{
				const hkpShape* pShape = pShapeCollection->getChildShape(ShapeKey, TempBuffer);
				RenderShape(transform, pShape, color, wireframe, ignoreZ);
				ShapeKey = pShapeCollection->getNextKey(ShapeKey);
			}
			break;
		}
		case HK_SHAPE_CONVEX_VERTICES:
		{
			const hkpConvexVerticesShape* hull = static_cast<const hkpConvexVerticesShape*>(shape);
			hkArray<hkVector4> verts;
			hull->getOriginalVertices(verts);
			static TArray<TVector> lineList;
			lineList.Clear();
			for (int i = 1; i < verts.getSize(); i++)
			{
				lineList.Add(ToSlayerVector(verts[i - 1]));
				lineList.Add(ToSlayerVector(verts[i]));
			}
			TRnd3DPrim::List(transform, lineList, CONTEXTPRIM_VERTLIST, color, 1.0f, ignoreZ, -1);
			break;
		}
		case HK_SHAPE_TRIANGLE_COLLECTION:
		{
			hkTransform tm;
			tm.setIdentity();
			hkAabb aabb;
			shape->getAabb(tm, 0.0f, aabb);
			aabb.m_max.sub4(aabb.m_min); // the original subtracts m_min twice: hkDims below is max - 2 * min
			hkVector4 hkDims;
			hkDims.setSub4(aabb.m_max, aabb.m_min);
			TVector dims = ToSlayerVector(hkDims);
			TRnd3DPrim::Box(transform, dims.x, dims.y, dims.z, color, wireframe, ignoreZ, -1);
			TRnd3DPrim::Matrix(transform, 12.0f, 0.5f);












			break;
		}
		default:
			TRnd3DPrim::Matrix(transform, 12.0f, 1.0f);
			break;
	}

}

// Draws character bounds, and if switched on defensive capsules and ragdolls, within watchRange.
void TVisualDebugger::RenderCtrlF1Style() // FUNCTION: SHH 0x10f88720
{
	const TMatrix4& cameraMatrix = TGO::GetCamera()->Mtx_GetWorld();

	for (const TEntityNode<TObjectInterface>* pRBListNode = Instance()->GetEntityList().GetNext(); pRBListNode != 0; pRBListNode = pRBListNode->GetNext())
	{
		const TObjectInterface* pObjectInterface = pRBListNode->GetEntityNodeData();

		for (int i = 0, Count = pObjectInterface->GetRigidBodies().Length(); i < Count; ++i)
		{
			const TRigidBody* pRigidBody = pObjectInterface->GetRigidBodies()[i];

			if (!pRigidBody->IsEnabled())
				continue;

			if (!pRigidBody->GetRigidBody() || !pRigidBody->GetOwner() || !pRigidBody->GetRigidBody()->getWorld())
				continue;

			float DistanceSquared = (cameraMatrix.rl - ToSlayerVector(pRigidBody->GetRigidBody()->getPosition())).LengthSquared();
			if (DistanceSquared > IStandard->base.pIF->pDynamicParams->watchRange * IStandard->base.pIF->pDynamicParams->watchRange)
				continue;

			PHYSICS_CLASS PhysClass = static_cast<PHYSICS_CLASS>(hkpGroupFilter::getLayerFromFilterInfo(pRigidBody->GetPhysClass()));
			if (PhysClass != PHYSICS_CLASS_DEFENSIVECAPSULE && PhysClass != PHYSICS_CLASS_RAGDOLL)
				continue;

			TRGBA color(1.0f, 1.0f, 0.1f, 0.1f);
			if (!pRigidBody->GetRigidBody()->isActive())
			{
				color.r = 0.1f;
				color.g = 1.0f;
				color.b = 0.1f;
				color.a = 1.0f;
			}

			if (PhysClass == PHYSICS_CLASS_DEFENSIVECAPSULE)
			{
				if (!IStandard->base.pIF->pDynamicParams->bDrawHavokCapsules)
					continue;
				color.r = 0.1f;
				color.g = 0.1f;
				color.b = 0.9f;
				color.a = 1.0f;
			}

			if (PhysClass == PHYSICS_CLASS_RAGDOLL)
			{
				if (!IStandard->base.pIF->pDynamicParams->bDrawHavokRagdoll)
					continue;
			}

			RenderShape(pRigidBody->GetWorldTransform(), pRigidBody->GetShape(), color, true, true);
		}
	}

	for (const TEntityNode<TCharacterProxy>* pCPListNode = TPhysicsManager::Instance()->GetProxyList().GetNext(); pCPListNode != 0; pCPListNode = pCPListNode->GetNext())
	{
		const TCharacterProxy* pCharacterProxy = pCPListNode->GetEntityNodeData();

		TRGBA outlineColor(1.0f, 0.5f, 0.5f, 0.2f);
		TMatrix4 tm(true);
		tm.rl = pCharacterProxy->GetSlayerPosition();

		if (pCharacterProxy->GetProxyShape())
		{
			float DistanceSquared = (cameraMatrix.rl - tm.rl).LengthSquared();
			if (DistanceSquared > IStandard->base.pIF->pDynamicParams->watchRange * IStandard->base.pIF->pDynamicParams->watchRange)
				continue;

			RenderShape(tm, pCharacterProxy->GetProxyShape(), outlineColor, true, false);
		}
	}
}

// Draws phantoms (1), fixed (2), moving (4) and MOPP mesh (8) bodies, far to near. 0 draws characters instead.
void TVisualDebugger::Render(int flags) // FUNCTION: SHH 0x10f88d00
{
	if (!flags)
	{
		RenderCtrlF1Style();
		return;
	}

	static TArray<TRenderPrim> renderList;
	renderList.Clear();
	const TMatrix4& cameraMatrix = TGO::GetCamera()->Mtx_GetWorld();
	THash<TCollisionRep*>& instanceTable = TPhysicsManager::Instance()->GetInstanceTable();
	THash<TCollisionRep*>::iterator it;
	for (it = instanceTable.begin(); it != instanceTable.end(); ++it)
	{
		TCollisionRep* rep = it.second();

		if (!rep->IsEnabled())
			continue;

		TRigidBody* rb = rtti_cast<TRigidBody>(rep);

		if (rb)
		{
			PHYSICS_CLASS physClass = static_cast<PHYSICS_CLASS>(hkpGroupFilter::getLayerFromFilterInfo(rb->GetPhysClass()));

			bool bRender = false;

			if (physClass == PHYSICS_CLASS_DEFENSIVECAPSULE)
				continue;

			if (physClass == PHYSICS_CLASS_RAGDOLL)
				continue;

			if ((flags & 8) > 0 && rb->GetShape()->getType() == HK_SHAPE_MOPP)
				bRender = true;
			else if ((flags & 4) > 0 && !rb->GetRigidBody()->isFixed())
				bRender = true;
			else if ((flags & 2) > 0 && rb->GetRigidBody()->isFixed())
				bRender = true;

			if (bRender)
			{
				TRenderPrim prim;
				prim.m_rep = rep;

				TMatrix4 transform = ToSlayerTransform(rb->GetRigidBody()->getTransform());

				float DistanceSquared = (cameraMatrix.rl - transform.rl).LengthSquared();
				if (DistanceSquared > IStandard->base.pIF->pDynamicParams->watchRange * IStandard->base.pIF->pDynamicParams->watchRange)
					continue;

				prim.m_distFromCamera = (transform.rl - cameraMatrix.rl) ^ cameraMatrix.rz;
				renderList.Add(prim);
			}
		}
		else
		{
			TPhantom* phantom = rtti_cast<TPhantom>(rep);

			if (phantom)
			{
				bool bRender = false;

				if ((flags & 1) > 0)
					bRender = true;

				if (bRender)
				{
					TRenderPrim prim;
					prim.m_rep = rep;

					TMatrix4 transform = ToSlayerTransform(phantom->GetPhantom()->getTransform());

					float DistanceSquared = (cameraMatrix.rl - transform.rl).LengthSquared();
					if (DistanceSquared > IStandard->base.pIF->pDynamicParams->watchRange * IStandard->base.pIF->pDynamicParams->watchRange)
						continue;

					prim.m_distFromCamera = (transform.rl - cameraMatrix.rl) ^ cameraMatrix.rz;
					renderList.Add(prim);
				}
			}
		}
	}

	for (int i = 0; i < renderList.Length() - 1; ++i)
	{
		for (int j = i + 1; j < renderList.Length(); ++j)
		{
			if (renderList[i].m_distFromCamera < renderList[j].m_distFromCamera)
			{
				TRenderPrim temp = renderList[i];
				renderList[i] = renderList[j];
				renderList[j] = temp;
			}
		}
	}

	for (int i = 0; i < renderList.Length(); ++i)
	{
		unsigned int hash = reinterpret_cast<unsigned int>(renderList[i].m_rep);
		float r = (hash & 0x3c00) * 0.00000651f;
		float g = (hash & 0x3ff) * 0.0009775f;
		float b = (hash & 0xffc000) * 0.0000000597f;
		TRGBA fillColor(0.15f, r, g, b);
		TRGBA outlineColor(1.0f, r, g, b);

		const TRigidBody* rb = rtti_cast<const TRigidBody>(renderList[i].m_rep);
		if (rb)
		{
			if (!rb->IsEnabled())
				continue;

			if (!rb->IsActive())
			{
				fillColor = TRGBA(0.15f, 0.3f, 0.3f, 0.3f);
				outlineColor = fillColor;
				outlineColor.a = 0.5f;
			}

			RenderShape(rb->GetWorldTransform(), rb->GetShape(), fillColor, false, false);
		}
		else
		{
			const TPhantom* phantom = rtti_cast<const TPhantom>(renderList[i].m_rep);
			if (phantom)
			{
				TMatrix4 tm = ToSlayerTransform(phantom->GetPhantom()->getTransform());
				tm.rl += *tm.Get_Matrix3() * phantom->GetProps().m_offset;
				fillColor.Set(0.3f, 1.0f, 0.5f, 0.25f);
				outlineColor.Set(1.0f, 1.0f, 0.5f, 0.25f);
				RenderShape(tm, phantom->GetShape(), fillColor, false, false);
			}
		}
	}
}































































// Draws the open part of the Havok timing tree, one line per node, with its call count and time in
// milliseconds. The selected node is yellow and marked with '>'. A + or - shows whether a node with children is
// closed or open. The root itself is not drawn.
void PrintMonitors(hkMonitorStreamAnalyzer::Node* node, int depth, hkMonitorStreamAnalyzer::Node* activeNode, TVector2& offset, const TRectangle& rect, const TVector2& textExtent, void* hDbgWnd) // FUNCTION: SHH 0x10f89d20
{
	if (depth != 0)
	{
		bool isActive = (activeNode == node);
		TString line;
		line.Append(isActive ? '>' : ' ');
		for (int i = 0; i < depth; ++i)
		{
			line.Append(' ');
		}
		if (node->m_children.getSize() > 0)
		{
			line.Append((node->m_userFlags & 1) ? '-' : '+');
		}
		else
		{
			line.Append(' ');
		}
		int count = node->m_count[0];
		line.Append(TString("%-12s(%4i): ", node->m_name, count));
		line.Append(TString("%-6.3f", node->m_value[0]));
		IStandard->base.pIF->lpConsole->DrawDebugString(hDbgWnd, *line, offset,
			isActive ? TColor(255, 255, 255, 0) : TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		offset.y += textExtent.y;
	}
	if (node->m_userFlags & 1)
	{
		for (int i = 0; i < node->m_children.getSize(); ++i)
		{
			PrintMonitors(node->m_children[i], depth + 1, activeNode, offset, rect, textExtent, hDbgWnd);
		}
	}
}
// Enlarges Havok's timing buffer to at least 2 MB on the first call. Always returns true.
bool CheckMonitorStream() // FUNCTION: SHH 0x10f89f70
{
	static bool monitorStreamResized = false;
	if (!monitorStreamResized)
	{
		hkMonitorStream& stream = hkMonitorStream::getInstance();
		enum { MonitorBufferSize = 2 * 1024 * 1024 };
		const int bufferSize = stream.getCapacity() - stream.getStart();
		if (bufferSize < MonitorBufferSize)
			stream.resize(MonitorBufferSize);
		stream.reset();
		monitorStreamResized = true;
	}
	return true;
}













// Starts without a timing tree. The first draw creates it.
TConsoleDebugDisplayHavokPerf::TConsoleDebugDisplayHavokPerf() // FUNCTION: SHH 0x10f89fe0
	: m_statsTree(0), m_activeNode(0)
{
}
// Prepares Havok's timing buffer, or hides the window again if the game has not finished a full frame yet.
void TConsoleDebugDisplayHavokPerf::Show() // FUNCTION: SHH 0x10f8a060
{

	if (!TGO::FullFrameHasElapsed() || !CheckMonitorStream())
		static_cast<TConsoleWindow*>(m_hDbgWnd)->SetVisible(false);

}

// Does nothing. The collected timings are kept while the window is hidden.
void TConsoleDebugDisplayHavokPerf::Hide() // FUNCTION: SHH 0x10f8a0a0
{
}

void PrintMonitors(hkMonitorStreamAnalyzer::Node* node, int depth, hkMonitorStreamAnalyzer::Node* activeNode, TVector2& offset, const TRectangle& rect, const TVector2& textExtent, void* hDbgWnd);
// Draws a smoothed tree of Havok's timings, and lets the arrow keys select, open and close its nodes.
void TConsoleDebugDisplayHavokPerf::DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent) // FUNCTION: SHH 0x10f8a0b0
{
	hkMonitorStreamFrameInfo frameInfo;
	frameInfo.m_indexOfTimer0 = 0;
	frameInfo.m_indexOfTimer1 = -1;
	frameInfo.m_timerFactor0 = static_cast<float>(1000.0 / hkStopwatch::getTicksPerSecond());
	frameInfo.m_timerFactor1 = 1.0f;
	frameInfo.m_absoluteTimeCounter = hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0;

	char* frameStart = hkMonitorStream::getInstance().getStart();
	char* frameEnd = hkMonitorStream::getInstance().getEnd();

	if (!m_statsTree)
	{
		hkObjectArray<hkString> streamNames;
		streamNames.pushBack("Main");
		m_statsTree = hkMonitorStreamAnalyzer::makeStatisticsTreeForSingleFrame(frameStart, frameEnd, frameInfo, "/", true);
		m_activeNode = 0;
	}
	else
	{
		hkMonitorStreamAnalyzer::Node* currentTree = hkMonitorStreamAnalyzer::makeStatisticsTreeForSingleFrame(frameStart, frameEnd, frameInfo, "/", true);
		hkMonitorStreamAnalyzer::mergeTreesForCombinedThreadSummary(m_statsTree, currentTree, 0, 0, 0.8f);
		delete currentTree;
	}

	hkMonitorStream::getInstance().reset();

	if (!m_activeNode && m_statsTree && m_statsTree->m_children.getSize() > 0)
	{
		m_statsTree->m_userFlags |= 1;
		m_activeNode = m_statsTree->m_children[0];
	}

	hkMonitorStreamAnalyzer::CursorKeys keys;
	keys.m_upPressed = IStandard->base.pIF->pInput->DebugKeyState(0xc8) == 1;
	keys.m_downPressed = IStandard->base.pIF->pInput->DebugKeyState(0xd0) == 1;
	keys.m_leftPressed = IStandard->base.pIF->pInput->DebugKeyState(0xcb) == 1;
	keys.m_rightPressed = IStandard->base.pIF->pInput->DebugKeyState(0xcd) == 1;

	m_activeNode = hkMonitorStreamAnalyzer::navigateMonitors(keys, m_activeNode);

	TVector2 offset;
	offset.x = 0.0f;
	offset.y = 0.0f;
	PrintMonitors(m_statsTree, 0, m_activeNode, offset, rect, textExtent, m_hDbgWnd);
}


























































// Writes Havok's memory statistics to a text file named after the current level.
void CreateMemorySnapshot() // FUNCTION: SHH 0x10f8a610
{
	TString outputName("physicsmem_%s.txt", IStandard->base.pIF->pStaticParams->strLevelName.GetBufPtr());
	hkOstream ostr(outputName.GetBufPtr());
	hkMemory::getInstance().printStatistics(&ostr);
}

// Returns a new debug display that shows Havok's timings.
TConsoleDebugDisplay* CreatePerformanceDebugDisplay() // FUNCTION: SHH 0x10f8a6c0
{
	return new TConsoleDebugDisplayHavokPerf;
}

// FUNCTION: SHH 0x10f8b900 ??_ETConsoleDebugDisplayHavokPerf@physics@@UAEPAXI@Z

// Always returns null, because there is no debug display for Havok's memory.
TConsoleDebugDisplay* CreateMemoryDebugDisplay() // FUNCTION: SHH 0x10f8a730
{
	return 0;
}

}


// FUNCTION: SHH 0x10f8b5b0 ?ToSlayerTransform@physics@@YA?AUTMatrix4@@ABVhkTransform@@@Z

// FUNCTION: SHH 0x10f8bac0 ??0iterator@?$THash@PAUTCollisionRep@physics@@@@QAE@PBU1@@Z // Verify the iterator constructor and post-increment referent.

// FUNCTION: SHH 0x10f8bb10 ??Eiterator@?$THash@PAUTCollisionRep@physics@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10f8bbe0 ??Eiterator@?$THash@PAUTCollisionRep@physics@@@@QAE?AU01@H@Z




// FUNCTION: SHH 0x10f8bfb0 ??1?$TArray@UTRenderPrim@physics@@@@UAE@XZ

// FUNCTION: SHH 0x10f8c0c0 ?Clear@?$TArray@UTRenderPrim@physics@@@@QAEXXZ

// FUNCTION: SHH 0x10f8c160 ?OnHeapSwitch@?$TArray@UTRenderPrim@physics@@@@UAEXXZ

// FUNCTION: SHH 0x10f8c1a0 ?OnHeapReset@?$TArray@UTRenderPrim@physics@@@@UAEXXZ

// FUNCTION: SHH 0x10f8c280 ?Add@?$TArray@UTRenderPrim@physics@@@@QAEHABUTRenderPrim@physics@@@Z

// FUNCTION: SHH 0x10f8c8e0 ?At@?$TArray@UTRenderPrim@physics@@@@QAEAAUTRenderPrim@physics@@H@Z

// FUNCTION: SHH 0x10f8c9d0 ?Expand@?$TArray@UTRenderPrim@physics@@@@AAEXH@Z

// FUNCTION: SHH 0x10f8ca70 ?MoveToNewBuffer@?$TArray@UTRenderPrim@physics@@@@AAEXXZ

// FUNCTION: SHH 0x10f8cd90 ?SetAllocLength@?$TArray@UTRenderPrim@physics@@@@QAEXH@Z

// FUNCTION: SHH 0x10f8cfd0 ?Allocate@?$TArray@UTRenderPrim@physics@@@@CAPAUTRenderPrim@physics@@H@Z

// FUNCTION: SHH 0x10f8d0b0 ?Erase@?$TArray@UTRenderPrim@physics@@@@QAEXPAUTRenderPrim@physics@@0@Z

// FUNCTION: SHH 0x10f8c700 ??_G?$TArray@UTRenderPrim@physics@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10f8c3f0 ??$rtti_cast@$$CBUTPhantom@physics@@@@YAPBUTPhantom@physics@@PBUTRTTI@@@Z


// FUNCTION: SHH 0x10f8b500 ?sub4@hkVector4@@QAEXABV1@@Z







class hkProcessContext;
// Copies the text. A null pointer gives an empty string.
inline hkString::hkString(const char* s) // FUNCTION: SHH 0x10f8b950
{
	if (s)
	{
		setLength(strLen(s));
		memCpy(m_string.begin(), s, m_string.getSize());
	}
	else
	{
		setLength(0);
		m_string[0] = 0;
	}
}
// Nothing to release beyond the members.
inline hkString::~hkString() // FUNCTION: SHH 0x10f8ba40
{
}

// FUNCTION: SHH 0x10f8bda0 // InstantiateHavokClass<hkpPhysicsContext>
// FUNCTION: SHH 0x10f8be50 // hkpPhysicsContext::operator delete
// FUNCTION: SHH 0x10f8bea0 // InstantiateHavokClass<hkVisualDebugger, hkArray<hkProcessContext*>>
// FUNCTION: SHH 0x10f8bf60 // hkVisualDebugger::operator delete
// FUNCTION: SHH 0x10f8bc50 ??1?$hkArray@D@@QAE@XZ

// FUNCTION: SHH 0x10f8bc70 ?setSize@?$hkArray@D@@QAEXH@Z

// FUNCTION: SHH 0x10f8bcf0 ??1?$hkArray@VhkVector4@@@@QAE@XZ

// FUNCTION: SHH 0x10f8bd10 ??1?$hkArray@PAVhkProcessContext@@@@QAE@XZ

// FUNCTION: SHH 0x10f8bd30 ?pushBack@?$hkArray@PAVhkProcessContext@@@@QAEXABQAVhkProcessContext@@@Z

// FUNCTION: SHH 0x10f8c7a0 ?releaseMemory@?$hkArray@D@@IAEXXZ

// FUNCTION: SHH 0x10f8c800 ?releaseMemory@?$hkArray@VhkVector4@@@@IAEXXZ

// FUNCTION: SHH 0x10f8c870 ?releaseMemory@?$hkArray@PAVhkProcessContext@@@@IAEXXZ

// Copies the text of another string.
inline hkString::hkString(const hkString& other) // FUNCTION: SHH 0x10f8c630
{
	setLength(other.getLength());
	memCpy(m_string.begin(), other.m_string.begin(), other.m_string.getSize());
}

// FUNCTION: SHH 0x10f8cd70 ??1?$hkArray@VhkString@@@@QAE@XZ

// FUNCTION: SHH 0x10f8d040 ?releaseMemory@?$hkArray@VhkString@@@@IAEXXZ

// FUNCTION: SHH 0x10f8d1c0 ?swap@?$hkArray@VhkString@@@@QAEXAAV1@@Z

// FUNCTION: SHH 0x10f8ba60 ??_GNode@hkMonitorStreamAnalyzer@@QAEPAXI@Z
// FUNCTION: SHH 0x10f8c740 ??_GhkString@@QAEPAXI@Z
// FUNCTION: SHH 0x10f8c620 ??3hkString@@SAXPAX0@Z
// FUNCTION: SHH 0x10f8c460 ??1?$hkObjectArray@VhkString@@@@QAE@XZ
// FUNCTION: SHH 0x10f8cb50 ?reserve@?$hkObjectArray@VhkString@@@@QAEXH@Z
// FUNCTION: SHH 0x10f8d020 ?swap@?$hkObjectArray@VhkString@@@@QAEXAAV1@@Z
// FUNCTION: SHH 0x10f8c500 ?pushBack@?$hkObjectArray@VhkString@@@@QAEXABVhkString@@@Z
