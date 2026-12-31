#pragma once

#include "LeafNode.h"

// —t: ğŒ”»’èƒm[ƒh
class ConditionNode : public LeafNode
{
public:
	ConditionNode();
	~ConditionNode() override;

	Status Tick(AIContext& context, const AIBlackboard& blackBord, AIMind& mind, const AISystemInfo& systemInfo, AIResult& result, float deltaTime) override;
};