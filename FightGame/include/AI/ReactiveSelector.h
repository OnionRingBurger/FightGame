#pragma once

#include "CompositeNode.h"

class ReactiveSelector : public CompositeNode
{
public:
	ReactiveSelector();
	~ReactiveSelector() override;

	Status Tick(AIContext& context, const AIBlackboard& blackBord, AIMind& mind, const AISystemInfo& systemInfo, AIResult& result, float deltaTime) override;
};
