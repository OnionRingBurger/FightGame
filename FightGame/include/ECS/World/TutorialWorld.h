#pragma once

#include "World.h"
class TutorialWorld : public World
{
public:
	TutorialWorld(IModelCacheAcquisition& a_modelCache,
		IUICacheAcquisition& a_uiCache,
		IEffectCacheAcquisition& a_effectCache,
		IAnimationCacheAcquisition& a_animationCache,
		std::function<void(int)> a_tutorialRequest,
		std::function<void(std::string)> a_worldRequest,
		Input& a_input,
		ComponentsSerialize& a_serialize,
		PrefabManager& a_prefabManager);

protected:
	virtual void InitAI(AIManager& a_aiManager) override;

	virtual void InitChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize) override;

	virtual Chunk CreateNewChunk(AIManager& a_aiManager) override;

	virtual void UpdateChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize) override;

	virtual void HandleSystemResponse(SystemResponse& a_response) override;

	virtual void SpawnPostProcessing(const std::vector<Entity>& entities, Chunk& a_chunk, SystemContext& a_context, AIManager& a_aiManager, const SpawnRequest& a_request) override;

	std::function<void(std::string)> worldRequest;
};