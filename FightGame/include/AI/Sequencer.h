#pragma once

#include "CompositeNode.h"

class Sequencer : public CompositeNode
{
public:
	Sequencer();
	~Sequencer() override;

	Status Tick(AIContext& context, const AIBlackboard& blackBord, AIMind& mind, const AISystemInfo& systemInfo, AIResult& result, float deltaTime) override;
};