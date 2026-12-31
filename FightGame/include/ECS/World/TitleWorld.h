#pragma once
#include "World.h"
class TitleWorld : public World
{
public:
	TitleWorld(IModelCacheAcquisition& a_modelCache,
		IUICacheAcquisition& a_uiCache,
		IEffectCacheAcquisition& a_effectCache,
		IAnimationCacheAcquisition& a_animationCache,
		std::function<void(int)> a_tutorialRequest,
		std::function<void(std::string)> a_worldRequest,
		std::function<void(int)> a_stageRequest,
		Input& a_input,
		ComponentsSerialize& a_serialize,
		PrefabManager& a_prefabManager
	);

protected:
	virtual void InitResponse(std::unique_ptr<SystemResponse>& response) override;

	virtual Chunk CreateNewChunk(AIManager& a_aiManager) override;

	virtual void InitChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize) override;

	virtual void UpdateChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize) override;

	virtual void HandleSystemResponse(SystemResponse& a_response) override;

	std::function<void(std::string)> worldRequest;
	std::function<void(int)> stageRequest;

};

