#include "AnimationCache.h"

void AnimationCache::Register(std::string key, std::unique_ptr<Animation> anime)
{
	// ÉLÅ[Ç…ìoò^
	cache.insert({ key, std::move(anime) });
}

bool AnimationCache::HasAnimation(std::string key)
{
	// ë∂ç›Ç∑ÇÈÇ»ÇÁtrue
	return cache.find(key) == cache.end();
}

// !!!New!!!
Animation* AnimationCache::GetAnimation(std::string key) const
{
	// ë∂ç›ÇµÇ»Ç¢èÍçáÇÕî≤ÇØÇÈ
	if (cache.find(key) == cache.end()) return nullptr;

	// ìoò^ÇµÇƒï‘Ç∑
	return cache.at(key).get();
}
