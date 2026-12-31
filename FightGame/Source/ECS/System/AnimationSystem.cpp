#include "AnimationSystem.h"
#include "Components.h"

bool ResetAnimator(Chunk& chunk, Entity entity, ComponentHandle<Animator>& animator)
{
	// キャラクターの場合通常モーションを設定
	ComponentHandle<CharacterAnimeKeys> keys = chunk.GetComponent<CharacterAnimeKeys>(entity);
	if (keys.IsValid())
	{
		animator->idleKey = keys.Look().idle;
		animator->currentAnimation = animator.Look().idleKey;
		return true;
	}
	return false;
}

void StepAnimation(Chunk& a_chunk, const SystemContext& context, ComponentHandle<Animator>& animator)
{
	animator->currentTime += 1.0f / 10.0f;

	// 再生しきる場合の終了時処理
	Animation* animation = context.animationCache.GetAnimation(animator.Look().currentAnimation);
	float overTime = 0.0f;
	if (animation->IsAnimeEnd(animator.Look().currentTime, overTime))
	{
		// 通常モーションだった場合ループする
		if (animator.Look().currentAnimation == animator.Look().idleKey)
		{
			animator->currentTime = overTime;
		}
		// 通常アニメーションに移行する
		else
		{
			animator->currentAnimation = animator.Look().idleKey;
			animator->currentTime = 0.0f;
		}
	}
}

void AnimatorSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView <ComponentTypes<Animator>>();

	for (auto it : view)
	{
		// アニメーターを取得
		ComponentHandle<Animator> animator = a_chunk.GetComponent<Animator>(it);

		// アニメーションが設定されていなかった場合保持コンポーネントに応じてリセットする
		if (animator.Look().currentAnimation == "")
		{
			bool safeReset = ResetAnimator(a_chunk, it, animator);
			// 正常にリセットできない場合抜ける
			if (safeReset) continue;
		}

		// アニメーションを変更
		if (animator.Look().request != "")
		{
			animator->currentAnimation = animator.Look().request;
			animator->currentTime = 0.0f;
			animator->request = "";
		}

		// 通常アニメーションを変更
		if (animator.Look().idleRequest != "")
		{
			animator->idleKey = animator.Look().idleRequest;
			if (animator.Look().currentAnimation == animator.Look().idleKey)
				animator->currentTime = 0.0f;
			animator->idleRequest = 0.0f;
		}

		// アニメーションを更新する
		StepAnimation(a_chunk, a_context, animator);

	}

}
