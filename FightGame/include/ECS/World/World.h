#ifndef ___WORLD_H___
#define ___WORLD_H___


#include <memory>
#include <vector>
#include <array>
#include <functional>

#include "Chunk.h"
#include "SystemContext.h"
#include "ECSData.h"
#include "SystemResponse.h"
#include "Loading.h"
#include "ThreadSafeQueue.h"
#include "IScene.h"
#include "IModelCacheAcquisition.h"
#include "IUICacheAcquisition.h"
#include "IEffectCacheAcquisition.h"
#include "IAnimationCacheAcquisition.h"
#include "AI/AIManager.h"
#include "ComponentsSerialize.h"
#include "EntitySpawnPort.h"
#include "PrefabManager.h"
#include "DrawResources.h"

enum WorldState
{
	USECHUNK,
	WAIT,
	IMGUI
};


class World
{
public:

	
	World(
		IModelCacheAcquisition& modelCache,
		IUICacheAcquisition& uiCache,
		IEffectCacheAcquisition& effectCache,
		IAnimationCacheAcquisition& animationCache,
		std::function<void(int)> tutorialRequest,
		Input& a_input,
		ComponentsSerialize& a_serialize,
		PrefabManager& a_prefabManager);
	~World();

	void InitWorld();

	void ContextUpdate(float a_delatTime);

	void UpdateWorld();

	void DrawWorld();

	bool IsEnd();

	void ChangeState(WorldState state);

private:

	void InitContext();
	void FrameEnd();

	void RequestSpawn();

	// Še‹@”\
	Chunk chunk;
	AIManager aiManager;
	EntitySpawnPort spawnPort;
	PrefabManager& prefabManager;
	std::unique_ptr<SystemResponse> systemResponse;
	// World‚ÌState“™
	WorldState m_state;
	bool isMouseLock;
	SystemContext context;
	DrawResources drawResources;
	bool isGameEnd;
	bool allLoadModel = false;

	ComponentsSerialize& serialize;

	static constexpr float kAIBehaviorTickInterval = 3.0f / 60.0f;

protected:

	virtual void InitResponse(std::unique_ptr<SystemResponse>& response);

	virtual void InitChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_systemResponse, AIManager& a_aiManager, ComponentsSerialize& a_serialize);

	virtual void InitAI(AIManager& a_aiManager);

	virtual Chunk CreateNewChunk(AIManager& a_aiManager);

	virtual void UpdateChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_systemResponse, AIManager& a_aiManager, ComponentsSerialize& a_serialize);

	virtual void UpdateIMGUI(Chunk& a_chunk, SystemContext& a_context);

	virtual void HandleSystemResponse(SystemResponse& a_response);

	virtual void SpawnPostProcessing(const std::vector<Entity>& entities, Chunk& a_chunk, SystemContext& a_context, AIManager& a_aiManager, const SpawnRequest& a_request);
};

#endif // !



