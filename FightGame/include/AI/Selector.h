#pragma once

#include "CompositeNode.h"

class Selector : public CompositeNode
{
public:
	Selector();
	~Selector() override;

	Status Tick(AIContext& context, const AIBlackboard& blackBord, AIMind& mind, const AISystemInfo& systemInfo, AIResult& result, float deltaTime) override;
};