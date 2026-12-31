#pragma once
#include <string>

class Animation;

class IAnimationCacheAcquisition
{
public:
	// Animation‚ðŽæ“¾
	virtual Animation* GetAnimation(std::string key) const = 0;
};
