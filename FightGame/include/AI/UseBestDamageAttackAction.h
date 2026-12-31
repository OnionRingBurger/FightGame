#pragma once

#include "ActionNode.h"

class UseBestDamageAttackAction : public ActionNode
{
public:
	UseBestDamageAttackAction();
	~UseBestDamageAttackAction() override;

	Status Tick(AIContext& context, const AIBlackboard& blackBord, AIMind& mind, const AISystemInfo& systemInfo, AIResult& result, float deltaTime) override;
};
