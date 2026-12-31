#include "AI/Node.h"

Node::Node()
	: hierarchy(0)
	, nodeIndex(0)
{
}

Node::~Node()
{
}

void Node::SetNodePosition(int a_hierarchy, int a_nodeIndex)
{
	hierarchy = a_hierarchy;
	nodeIndex = a_nodeIndex;
}