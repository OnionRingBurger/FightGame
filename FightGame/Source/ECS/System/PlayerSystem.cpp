#include "PlayerSystem.h"
#include "Components.h"
#include "SystemAssist.h"
#include "Sound.h"
#include "Defines.h"
#include "GameData.h"

using namespace Component;

// プレイヤー死亡時の機能
void PlayerDeadSystem(Chunk& a_chunk, const SystemContext& a_context, ISystemResponse& a_response)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<PlayerTag, DeadState>>();
	for (auto it : view)
	{
		// コンポーネントを取得し、死亡確認
		ComponentHandle<DeadState> dead = a_chunk.GetComponent<DeadState>(it);
		if (!dead.Look().isDead) continue; // 死んでいなかったら抜ける

		// 制御を削除
		a_chunk.DeleteChunkComponent(it, PlayerTag::kTypeId);
		a_chunk.DeleteChunkComponent(it, InputMove::kTypeId);

		// 消滅までの制限時間とエフェクトを追加
		a_chunk.AddComponent(it, LifeTime(2.5f));
		a_chunk.AddComponent(it, LifeTimeEndEffect(false, "", true, kBossDeadBrokenEffectKey));


		// 振動させる
		float3 shakePower = float3(0.03f, 0.03f, 0.03f);
		float3 shakeAmp = float3(2.5f, 2.5f, 2.5f);
		float shakeTime = 300.0f;
		
		a_chunk.SetComponent(it, ShakeComponent(shakePower, shakeAmp, shakeTime, 1.0f));

		// 死亡時の音を流す
		PlaySound(LoadSound("Assets/Sound/dead.mp3"));
		PlaySound(LoadSound("Assets/Sound/dead2.mp3"));
		PlaySound(LoadSound("Assets/Sound/enemydead.mp3"));

		// ヒットストップを流す
		a_response.AddStopTime(60.0f, 60.0f, 0.00f);



	}
}


// プレイヤーのジャンプ機能
void PlayerJumpSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<MoveInputResult, ActionMask, JumpPower>>();

	for (auto it : view)
	{
		// ステートを確認し、アクション可能な場合のみ処理を行う
		if (!IsActionAllowed(a_chunk, it, ActionFlag_Jump)) continue;

		// TODO 本当にこのチェックの方法正しい？
		const ComponentHandle<JumpAction> jump = a_chunk.GetComponent<JumpAction>(it);
		if (jump.IsValid()) continue;

		const ComponentHandle<MoveInputResult> result = a_chunk.GetComponent<MoveInputResult>(it);
		if (!result.Look().useJump) continue;

		// 攻撃中だった場合キャンセルする
		CancelPlayerAttackIfAble(a_chunk, it);

		const ComponentHandle<JumpPower> jumpPower = a_chunk.GetComponent<JumpPower>(it);
		a_chunk.AddComponent(it, JumpAction());

		// ジャンプの速度を追加する
		ComponentHandle<Velocity> velocity = a_chunk.GetComponent<Velocity>(it);
		if (!velocity.IsValid())
		{
			a_chunk.AddComponent(it, Velocity());
			velocity = a_chunk.GetComponent<Velocity>(it);
		}
		velocity->x = jumpPower.Look().initialVelocity.x;
		velocity->y = jumpPower.Look().initialVelocity.y;
		velocity->z = jumpPower.Look().initialVelocity.z;

		// ジャンプ音を流す
		std::string path = kSoundAssetPath;
		path += "jump.mp3";

		// タイトル画面じゃなかったら音を出す
		ComponentHandle<InputSource> source = a_chunk.GetComponent<InputSource>(it);
		if(source.Look().jump != InputOrigin::Title) PlaySound(LoadSound(path.c_str()));
	}
}

// プレイヤーの回復
void PlayerHealSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<PlayerHeal>>();

	// HPを取得
	Entity player = GetPlayer(a_chunk, float3());
	ComponentHandle<HitPoint> hp = a_chunk.GetComponent<HitPoint>(player);

	for (auto it : view)
	{
		// HPを回復する
		ComponentHandle<PlayerHeal> heal = a_chunk.GetComponent<PlayerHeal>(it);
		float healedHP = hp.Look().currentHP + heal.Look().healValue;
		hp->currentHP = std::min(healedHP, hp.Look().maxHP);
		// 回復Effectを生成
		a_chunk.CreateNewEntity(
			MOVE_AND_TRANSFORM_COMPONENT(
				float3(),
				float3(),
				float3(1.0f, 1.0f, 1.0f)
			),
			FollowPosition(float3(), player),
			PosePosState(POSE_POS_FOLLOW),
			EfkEffectKey(kPlayerHealKey, false)
		);

		PlaySound(LoadSound("Assets/Sound/heal.mp3"));

		// 回復Entityを削除
		a_chunk.DeleteChunkEntity(it);
	}
}
