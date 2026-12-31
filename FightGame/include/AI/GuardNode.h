#pragma once

#include "ActionNode.h"

class GuardNode : public ActionNode
{
public:
	GuardNode();
	~GuardNode() override;

	Status Tick(AIContext& context, const AIBlackboard& blackBord, AIMind& mind, const AISystemInfo& systemInfo, AIResult& result, float deltaTime) override;
};
