#pragma once

#include "ActionNode.h"

class UseLingeringAttackAction : public ActionNode
{
public:
	UseLingeringAttackAction();
	~UseLingeringAttackAction() override;

	Status Tick(AIContext& context, const AIBlackboard& blackBord, AIMind& mind, const AISystemInfo& systemInfo, AIResult& result, float deltaTime) override;
};
