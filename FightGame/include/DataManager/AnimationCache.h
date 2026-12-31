#pragma once
#include "unordered_map"
#include "Animation.h"
#include "IAnimationCacheAcquisition.h"

class AnimationCache : public IAnimationCacheAcquisition
{
public:
    // 登録関数
    void Register(std::string key, std::unique_ptr<Animation> anime);

    // アニメーションを取得
    Animation* GetAnimation(std::string key) const override;

private:
    // キャッシュ
    std::unordered_map<std::string, std::unique_ptr<Animation>> cache;

    // アニメーションが存在するならtrue
    bool HasAnimation(std::string key);
};
