#include "AI/ActionNode.h"

ActionNode::ActionNode()
{
}

ActionNode::~ActionNode()
{
}

Node::Status ActionNode::Tick(AIContext& context, const AIBlackboard& blackBord, AIMind& mind, const AISystemInfo& systemInfo, AIResult& result, float deltaTime)
{
	(void)context;
	(void)blackBord;
	(void)mind;
	(void)systemInfo;
	(void)result;
	(void)deltaTime;
	return NODE_FAILURE;
}
