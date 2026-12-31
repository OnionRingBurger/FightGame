#pragma once

#include "World.h"
class ProtoWorld : public World
{
public:
	ProtoWorld(IModelCacheAcquisition& a_modelCache,
		IUICacheAcquisition& a_uiCache,
		IEffectCacheAcquisition& a_effectCache,
		IAnimationCacheAcquisition& a_animationCache,
		std::function<void(int)> a_tutorialRequest,
		std::function<void(std::string)> a_worldRequest,
		std::function<void(int)> a_stageRequest,
		Input& a_input,
		ComponentsSerialize& a_serialize,
		PrefabManager& a_prefabManager,
		int a_stage);

protected:
	virtual void InitResponse(std::unique_ptr<SystemResponse>& response) override;

	virtual void InitAI(AIManager& a_aiManager) override;

	virtual void InitChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize) override;

	virtual Chunk CreateNewChunk(AIManager& a_aiManager) override;

	void StageToComponent(std::vector<std::string>& phaseKeys, Component::StageData& data, Component::AlphaBlendComponent& floorColor, Component::AlphaBlendComponent& seaColor);

	virtual void UpdateChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize) override;

	virtual void HandleSystemResponse(SystemResponse& a_response) override;

	virtual void SpawnPostProcessing(const std::vector<Entity>& entities, Chunk& a_chunk, SystemContext& a_context, AIManager& a_aiManager, const SpawnRequest& a_request) override;

	virtual void StageToEntity(Chunk& a_chunk);

	std::function<void(std::string)> worldRequest;
	std::function<void(int)> stageRequest;

	int stage;
};