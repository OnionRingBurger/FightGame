#include "EffectSystem.h"
#include "Components.h"
#include "Sound.h"
#include "Defines.h"
#include "GameData.h"
#include "SystemAssist.h"
#include "MathAssist.h"
#include "GameSystemResponse.h"

using namespace Component;

// UIをフェードさせる
void FadeUISystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<FadeUI>>();

	for (auto it : view)
	{
		// コンポーネントを取得
		ComponentHandle<UIComponent> ui = a_chunk.GetComponent<UIComponent>(it);
		ComponentHandle<FadeUI> fade = a_chunk.GetComponent<FadeUI>(it);

		// 進行度を進める
		float speed = fade.Look().fadeSpeed;
		fade->progress = std::clamp(fade.Look().progress + speed * a_context.effectStepTime, 0.0f, 1.0f);

		// フェードアップ、ダウンに応じて透明度の補完数値を決定
		float target = 1.0f;
		float start = 0.0f;

		if (fade.Look().fadeType == FadeType::FADE_UP)
		{
			start = fade.Look().min;
			target = fade.Look().max;
		}
		else if(fade.Look().fadeType == FadeType::FADE_DOWN)
		{
			start = fade.Look().max;
			target = fade.Look().min;
		}

		// 進行度に応じて線形補完する
		ui->alpha = Lerp(start, target, fade.Look().progress);

		// 以下フェード切り替え処理
		// フェード切り替えがない場合抜ける
		ComponentHandle<FadeChange> change = a_chunk.GetComponent<FadeChange>(it);
		if (!change.IsValid())
		{
			continue;
		}

		// 切り替え不可や、フェードしきっていない場合切り替えない
		if (change.Look().isWait) continue;
		if (fade.Look().progress < 1.0f) continue;

		// フェードしきった後の待機時間を消化
		if (change.Look().maxCoolTime > change.Look().duration)
		{
			float newChangeDuration = change.Look().duration + a_context.effectStepTime;
			change->duration = std::clamp(newChangeDuration, 0.0f, change.Look().maxCoolTime);
			continue;
		}

		// 進行度をリセットして切り替える
		fade->progress = 0.0f;
		change->duration = 0.0f;
		switch (change.Look().type)
		{
		case FadeChungeType::FADE_CHANGE_FLICKER:
			if (fade->fadeType == FADE_DOWN) fade->fadeType = FADE_UP;
			else if (fade->fadeType == FADE_UP)	fade->fadeType = FADE_DOWN;
			break;
			
		}
	}
}

// エフェクト生成
void CreateEffectSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	// キー入力による生成
	ComponentView keyView = a_chunk.GetView<ComponentTypes<EffectKey>>();
	for (auto it : keyView)
	{
		// キー入力を取得、入力されていなかったら抜ける
		const ComponentHandle<EffectKey> effectKey = a_chunk.GetComponent<EffectKey>(it);
		if (!a_context.input.IsRegisterTrigger(effectKey.Look().key)) continue;

		// 入力されたので生成
		Entity createEffect = a_chunk.CreateNewEntity(
			CreateEffect(effectKey.Look().type)
		);

		// 使いまわさない場合はコンポーネントを削除する
		if (!effectKey.Look().isRecycling)
		{
			a_chunk.DeleteChunkEntity(it);
		}
	}

	ComponentView createView = a_chunk.GetView<ComponentTypes<CreateEffect>>();

	for (auto it : createView)
	{
		// コンポーネントを取得
		ComponentHandle<CreateEffect> effect = a_chunk.GetComponent<CreateEffect>(it);
		float2 posOffset = effect.Look().posOffset;
		float angleOffset = effect.Look().angleOffset;

		// 待ち時間だった場合抜ける
		if (effect.Look().duration < effect.Look().maxWaitTime)
		{
			effect->duration += a_context.deltaTime;
			continue;
		}

		// 種類に応じてエフェクトを生成
		switch (effect.Look().type)
		{
		case WHITEFADE_UP:
		{
			// フェードイン画像を生成速度を分けて2枚重ねて出す
			Entity whiteFade = a_chunk.CreateNewEntity(
				UIComponent("WhiteFade", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 0.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_UP, 0.01f)
			);
			Entity whiteBack = a_chunk.CreateNewEntity(
				UIComponent("WhiteFadeBack", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 0.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_UP, 0.006f)
			);

			break;
		}

		case WHITEFADE_CLEAR:
		{
			// 生成速度を2毎分けてフェードを解除
			Entity whiteFadeClear = a_chunk.CreateNewEntity(
				UIComponent("WhiteFade", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_DOWN, 0.03f)
			);

			Entity whiteBackClear = a_chunk.CreateNewEntity(
				UIComponent("WhiteFadeBack", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_DOWN, 0.0225f)
			);

			break;
		}

		case WHITEMINIFADE_UP:
		{
			// 上のフェードの高速版
			Entity whiteMiniFade = a_chunk.CreateNewEntity(
				UIComponent("WhiteFade", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 0.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_UP, 0.02f)
			);

			Entity whiteMiniBack = a_chunk.CreateNewEntity(
				UIComponent("WhiteFadeBack", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 0.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_UP, 0.015f)
			);

			break;
		}
		case WHITEMINIFADE_CLEAR:
		{
			// 上のフェード解除の高速版
			Entity whiteMiniFadeClear = a_chunk.CreateNewEntity(
				UIComponent("WhiteFade", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_DOWN, 0.08f)
			);

			Entity whiteMiniBackClear = a_chunk.CreateNewEntity(
				UIComponent("WhiteFadeBack", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_DOWN, 0.12f)
			);

			break;
		}


		case DARKFADE_UP:
		{
			// 上のフェードの暗い版
			// フェードイン画像を生成速度を分けて2枚重ねて出す
			Entity darkFadeMini = a_chunk.CreateNewEntity(
				UIComponent("DarkFadeMini", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 0.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_UP, 0.005f)
			);
			Entity darkFade = a_chunk.CreateNewEntity(
				UIComponent("DarkFade", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 0.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_UP, 0.004f)
			);

			break;
		}

		case DARKFADE_CLEAR:
		{
			// 上のフェードの暗い版
			// 生成速度を2毎分けてフェードを解除
			Entity darkFadeMiniClear = a_chunk.CreateNewEntity(
				UIComponent("DarkFadeMini", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_DOWN, 0.02f)
			);
			Entity darkFadeClear = a_chunk.CreateNewEntity(
				UIComponent("DarkFade", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDrawLow),
				FadeUI(FADE_DOWN, 0.006f)
			);

			break;
		}
		case SPEEDLINEFADE:
		{
			// 集中線画像を出す
			Entity speedLine = a_chunk.CreateNewEntity(
				UIComponent("Speedline", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f),
				FadeUI(FADE_DOWN, 0.05f)
			);

			break;
		}

		case SHOTFLASH:
		{
			// 射撃時の画面フラッシュ
			Entity shotFlash = a_chunk.CreateNewEntity(
				UIComponent("WhiteFade", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f),
				FadeUI(FADE_DOWN, 0.08f)
			);

			break;
		}

		case DAMAGE_EFFECT:
		{
			// 被弾エフェクト、集中線も出す
			Entity damageEffect = a_chunk.CreateNewEntity(
				UIComponent("DamageEffect", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f),
				FadeUI(FADE_DOWN, 0.04f)
			);

			Entity damageSpeedLine = a_chunk.CreateNewEntity(
				UIComponent("Speedline", float2(0.0f, 0.0f) + posOffset, float2(2.7f, 2.7f), 0.0f + angleOffset, 1.0f),
				FadeUI(FADE_DOWN, 0.1f)
			);

			break;
		}

		case DAMAGE_DIRECTION:
		{

			// 被弾方向を表すエフェクト
			Entity damageDirEffect = a_chunk.CreateNewEntity(
				UIComponent("DamageDirectionEffect", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f),
				FadeUI(FADE_DOWN, 0.04f)
			);

			break;
		}

		case BATTLESTART:
		{
			// 戦闘開始演出
			Entity battleStart = a_chunk.CreateNewEntity(
				UIComponent("BattleStart", float2(0.0f, 4.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f, float2(1.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDraw),
				UIPosLerp(float2(0.0f, 2.0f) + posOffset, posOffset, 18.0f),
				UIScaleLerp(float2(0.6f * 5.8f, 0.48f * 5.8f), float2(0.6f, 0.48f), 18.0f),
				LifeTime(130.0f),
				DropUI({ "Assets/Sound/startui.mp3", "Assets/Sound/startui2.mp3" })

			);

			break;
		}

		case GAMECLEAR:
		{
			// クリア演出

			// 半透明の背景
			Entity gameClearBack = a_chunk.CreateNewEntity(
				UIComponent("ClearBack", float2(0.0f, 0.0f) + posOffset, float2(4.0f, 4.0f * (SCREEN_WIDTH / SCREEN_HEIGHT)), -10.0f + angleOffset, 0.3f, float2(), float2(7.0f, 7.0f), true, PriorityResultDrawLow),
				UVMove(float2(0.02f, 0.0f)),
				LifeTime(100.0f)
			);
			
			// クリア時の上からUIを落とす演出
			Entity gameClearFream = a_chunk.CreateNewEntity(
				UIComponent("GameEndFrame", float2(0.0f, 0.2f) + posOffset, float2(1.5f, 1.5f), 0.0f + angleOffset, 1.0f, float2(1.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityResultDraw),
				UIPosLerp(float2(0.0f, 2.0f) + posOffset, posOffset + 0.01f, 25.0f),
				UIScaleLerp(float2(2.1f * 5.8f, 1.5f * 5.8f), float2(2.1f, 1.5f), 25.0f),
				LifeTime(100.0f)
			);
			Entity gameClear = a_chunk.CreateNewEntity(
				UIComponent("GameEnd", float2(0.0f, 4.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f, float2(1.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityResultDraw),
				UIPosLerp(float2(0.0f, 2.0f) + posOffset, posOffset, 25.0f),
				UIScaleLerp(float2(1.0f * 5.8f, 0.66f * 5.8f), float2(1.0, 0.66f), 25.0f),
				LifeTime(100.0f)
			);

			// SEを鳴らす
			Entity clearSE = a_chunk.CreateNewEntity(
				SoundKey(false, 0.0f, "stageclear")
			);
			Entity clearSE2 = a_chunk.CreateNewEntity(
				SoundKey(false, 0.0f, "stageclear2")
			);

			break;
		}

		case STAGE_CLEAR_MOVIE:
		{

			// クリア演出
			Entity stageClear = a_chunk.CreateNewEntity(
				Name("StageClear"),
				MOVE_AND_TRANSFORM_COMPONENT(
					float3(0.0f, 0.0f, 0.0f),
					float3(-1.0f, 0.0f, 0.0f),
					float3(1.0f, 1.0f, 1.0f)
				),
				UIComponent("StageClear",float2(), float2(3.35f, 1.0f), 0.0f, 1.0f, float2(1.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDraw),
				SpriteComponent(float3(), float3(0.0f, 30.0f, 0.0f), true),
				LeapPosComponent(true, float3(0.0f, 1.6f, 20.0f) + kClearWorldPosition, float3(0.0f, 1.7f, 2.0f) + kClearWorldPosition, 45.0f),
				PosePosState(POSE_POS_LEAP),
				RailFly(0.01f, 0.01f),
				AngularVelocity(float3(0.1f, 0.0f, 0.0f))
			);

			break;
		}

		case WHITEWAVESTART:
		{
			// シーン遷移時の演出の入り
			float2 startPos = float2(-3.0f, 0.0f) + posOffset;
			float2 endPos = float2(0.0f, 0.0f) + posOffset;

			Entity clearCameraWave = a_chunk.CreateNewEntity(
				UIComponent("ClearCameraChange", startPos, float2(3.5f, 3.0f), 90.0f + angleOffset, 1.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDraw),
				UIPosLerp(startPos, endPos, 15.00)
			);

			break;
		}

		case WHITEWAVEEND:
		{
			// シーン遷移時の演出解除
			float2 startPos = float2(0.0f, 0.0f) + posOffset;
			float2 endPos = float2(3.0f, 0.0f) + posOffset;

			Entity clearCameraWave = a_chunk.CreateNewEntity(
				UIComponent("ClearCameraChange", startPos, float2(3.5f, 3.0f), 90.0f + angleOffset, 1.0f, float2(1.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDraw),
				UIPosLerp(startPos, endPos, 9.00)
			);

			Entity whiteMiniBackClear = a_chunk.CreateNewEntity(
				UIComponent("WhiteFadeBack", float2(0.0f, 0.0f) + posOffset, float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f, float2(0.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityFadeDraw),
				FadeUI(FADE_DOWN, 0.12f)
			);

			break;
		}

		case THUNDER_FADE:
		{
			// シーン雷のフラッシュバック演出
			Entity thunderFade = a_chunk.CreateNewEntity(
				Name("ThunderFade"),
				UIComponent("ThunderFade", float2(0.0f, 0.0f), float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f),
				FadeUI(FADE_DOWN, 0.02f),
				LifeTime(120.0f)
			);

			Entity thunderFlash = a_chunk.CreateNewEntity(
				Name("ThunderFlash"),
				UIComponent("ThunderFlash", float2(0.0f, 0.0f), float2(2.0f, 2.0f), 0.0f + angleOffset, 1.0f),
				FadeUI(FADE_DOWN, 0.05f),
				LifeTime(120.0f)
			);


			Entity thunderSE = a_chunk.CreateNewEntity(
				SoundKey(false, 0.0f, "thunder")
			);

			break;
		}


		}




		// エフェクト生成後にEntityを削除
		a_chunk.DeleteChunkEntity(it);
	}

}

// トレイル
void TrailInitSystem(Chunk& a_chunk, SystemContext& a_context)
{
	// !!!New!!!
	ComponentView trailView = a_chunk.GetView<ComponentTypes<TrailComponent>>();
	for (auto trailIt : trailView)
	{
		RegisterTrail(a_chunk, a_context, trailIt);
	}
}

void TrailSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	// 外部のトレイル要素を更新
	a_context.trailEffect->Update();

	ComponentView view = a_chunk.GetView<ComponentTypes<TrailComponent, Position, Rotation>>();
	for (auto it : view)
	{
		// ラインを追加
		ComponentHandle<TrailComponent> trailHandle = a_chunk.GetComponent<TrailComponent>(it);
		ComponentHandle<Rotation> rotation = a_chunk.GetComponent<Rotation>(it);

		// !!!New!!!
		float3 offset = GetForward(float3(rotation.Look().pitch, rotation.Look().yaw, rotation.Look().roll)) * trailHandle.Look().offsetScale;

		TrailUpdateData data(
			a_chunk.GetComponent<Position>(it).Look().stablePos + offset,
			trailHandle.Look().size,
			trailHandle.Look().shrinkageRate,
			trailHandle.Look().move
		);

		a_context.trailEffect->AddUpdateLine(trailHandle.Look().id, data);
	}
}

void UIMoveSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<UIComponent, UIAngularSpeed>>();
	for (auto it : view)
	{
		const ComponentHandle<UIAngularSpeed> angleSpeed = a_chunk.GetComponent<UIAngularSpeed>(it);
		ComponentHandle<UIComponent> ui = a_chunk.GetComponent<UIComponent>(it);

		ui->uiRotation += angleSpeed.Look().speed * a_context.effectStepTime;
	}
}

// UVを動かす
void UVMoveSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<UIComponent, UVMove>>();
	for (auto it : view)
	{
		// 移動方向にUVを動かす
		const ComponentHandle<UVMove> uvMove = a_chunk.GetComponent<UVMove>(it);
		ComponentHandle<UIComponent> ui = a_chunk.GetComponent<UIComponent>(it);

		ui->uvPos += uvMove.Look().moveSpeed * a_context.effectStepTime;
	}
}

// HPゲージ更新
void HPGaugeSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<UIComponent, HPGaugeUI>>();
	for (auto it : view)
	{
		// コンポーネント取得
		ComponentHandle<HPGaugeUI> gauge = a_chunk.GetComponent<HPGaugeUI>(it);
		ComponentHandle<UIComponent> ui = a_chunk.GetComponent<UIComponent>(it);

		// 対象のコンポーネントを取得
		Entity targetEntity = gauge.Look().target;
		ComponentHandle<HitPoint> targetHP = a_chunk.GetComponent<HitPoint>(targetEntity);

		// 対象のHPゲージがなかった場合ゲージ0にして抜ける
		if (!targetHP.IsValid())
		{
			ui->uiScale.x = 0.0f;
			continue;
		}
		
		// HP割合を計算
		float hpRatio = targetHP.Look().currentHP / targetHP.Look().maxHP;
		// HP割合に応じてUVと座標を変更
		ui->uvScale.x = hpRatio; 
		ui->uiScale.x = gauge.Look().gaugeScale.x * hpRatio;
		ui->uiPos.x = gauge.Look().gaugePos.x - gauge.Look().gaugeScale.x * (1 - hpRatio) / 2;
	}
}

void SpriteAnimationSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<SpriteAnimation>>();

	for (auto it : view)
	{
		ComponentHandle<SpriteAnimation> spriteAnim = a_chunk.GetComponent<SpriteAnimation>(it);

		if (spriteAnim.Look().countStepTime < spriteAnim.Look().maxCountStepTime)
		{
			spriteAnim->countStepTime += a_context.deltaTime;
			continue;
		}

		spriteAnim->countStepTime = 0.0f;

		int currentSprite = spriteAnim.Look().nextSprite;
		if (currentSprite == spriteAnim.Look().maxSprite)
		{
			if (!spriteAnim.Look().isLoop) continue;

			currentSprite = 0;
			spriteAnim->nextSprite = 0;
		}
		// 次使用予定のスプライトアニメ番号を更新する
		spriteAnim->nextSprite += 1;

		// 使用するアニメのUVを取得
		int2 spriteUVCount = spriteAnim.Look().spriteUVCount;
		float2 uvScale(
			1.0f / (float)spriteUVCount.x,
			1.0f / (float)spriteUVCount.y
		);
		int2 uvCount(
			currentSprite % spriteUVCount.x,
			currentSprite / spriteUVCount.y
		);
		float2 uvPos(
			uvScale.x * (float)uvCount.x,
			uvScale.y * (float)uvCount.y
		);

		// UVを更新
		ComponentHandle<UIComponent> ui = a_chunk.GetComponent<UIComponent>(it);
		if (ui.IsValid())
		{
			ui->uvPos = uvPos;
			ui->uvScale = uvScale;
		}
	}
}

void SpawnEfkEffectAreaSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<EfkEffectArea, Position>>();
	for (auto it : view)
	{
		// コンポーネントを取得
		ComponentHandle<EfkEffectArea> area = a_chunk.GetComponent<EfkEffectArea>(it);

		// スポーン間隔を更新
		area->currentDuration += a_context.deltaTime;

		// スポーン間隔中だった場合は抜ける
		if (area.Look().currentDuration < area.Look().spawnInteval)
		{
			continue;
		}

		// エフェクトがない場合抜ける
		if (area.Look().spawnEffectKeys.empty())
		{
			continue;
		}

		// 自身座標から見たの範囲内にランダムに生成位置を決定
		ComponentHandle<Position> pos = a_chunk.GetComponent<Position>(it);
		const float u1 = (float)(std::rand() % 10001) / 10000.0f;
		const float u2 = (float)(std::rand() % 10001) / 10000.0f;
		const float u3 = (float)(std::rand() % 10001) / 10000.0f;
		const float r = area.Look().spawnRadius * powf(u1, 1.0f / 3.0f);
		const float theta = 2.0f * PI * u2;
		const float phi = acosf(2.0f * u3 - 1.0f);
		const float offsetX = r * sinf(phi) * cosf(theta);
		const float offsetY = r * cosf(phi);
		const float offsetZ = r * sinf(phi) * sinf(theta);
		
		const float3 spawnPos(
			pos.Look().x + offsetX,
			pos.Look().y + offsetY,
			pos.Look().z + offsetZ
		);

		// 生成するエフェクトをランダムに決定
		const int effectKeyIndex = std::rand() % static_cast<int>(area.Look().spawnEffectKeys.size());

		// 生成
		a_chunk.CreateNewEntity(
			TRANSFORM_COMPONENT(spawnPos, float3(), float3(1.0f, 1.0f, 1.0f)),
			EfkEffectKey(area.Look().spawnEffectKeys[effectKeyIndex], false)
		);

		// 音がある場合ランダムに流す
		if (!area.Look().spawnSoundKeys.empty())
		{
			const int soundKeyIndex = std::rand() % static_cast<int>(area.Look().spawnSoundKeys.size());
			std::string key = kSoundAssetPath + area.Look().spawnSoundKeys.at(soundKeyIndex) + ".mp3";
			PlaySound(LoadSound(key.c_str()));
		}

		// 生成頻度をリセット、加速
		area->currentDuration = 0.0f;
		area->spawnInteval /= area.Look().spawnSpeedupRate;
	}
}

// Effekseerのエフェクト生成
void SpawnEfkEffectSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<EfkEffectKey, Position>, ComponentTypes<EfkEffectRuntime>>();

	for (auto it : view)
	{
		// 待機時間を処理
		ComponentHandle<EfkEffectKey> key = a_chunk.GetComponent<EfkEffectKey>(it);
		if (key.Look().waitTime > 0.0f)
		{
			key->waitTime -= a_context.deltaTime;
			key->waitTime = std::max(key.Look().waitTime, 0.0f);
			continue;
		}

		// エフェクトの基を取得
		Effekseer::EffectRef ref;
		if (!a_context.effectCache.TryGetEffect(key.Look().handleId, ref)) continue;

		// ループしない場合このコンポーネントを削除する
		if(!key.Look().isLoop) a_chunk.DeleteChunkComponent(it, EfkEffectKey::kTypeId);

		// 生成
		ComponentHandle<Position> pos = a_chunk.GetComponent<Position>(it);
		a_chunk.AddComponent(it, EfkEffectRuntime(GetEffectManager()->Play(ref, pos.Look().x, pos.Look().y, pos.Look().z), key.Look().isLoop));
	}
}

// エフェクシアのエフェクト更新
void UpdateEfkEffectSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<EfkEffectRuntime, Position>>();
	
	for (auto it : view)
	{
		// エフェクトを取得
		ComponentHandle<EfkEffectRuntime> runtime = a_chunk.GetComponent<EfkEffectRuntime>(it);
		const ComponentHandle<Position> pos = a_chunk.GetComponent<Position>(it);
		const ComponentHandle<Rotation> rot = a_chunk.GetComponent<Rotation>(it);

		// 終了していた場合削除する
		if (!GetEffectManager()->Exists(runtime.Look().handle))
		{
			if (runtime.Look().isLoop) a_chunk.DeleteChunkComponent(it, EfkEffectRuntime::kTypeId);
			else a_chunk.DeleteChunkEntity(it); 
			continue;
		}

		// 座標や回転、時間を更新
		GetEffectManager()->SetLocation(runtime.Look().handle, pos.Look().x, pos.Look().y, pos.Look().z);
		GetEffectManager()->SetRotation(runtime.Look().handle, rot.Look().pitch * RAD, rot.Look().yaw * RAD, rot.Look().roll * RAD);
		GetEffectManager()->UpdateHandle(runtime.Look().handle, a_context.deltaTime / 4);
	}

	// マネージャーも更新
	Effekseer::Manager::UpdateParameter updateParameter;
	GetEffectManager()->Update(updateParameter);
}

namespace
{
	constexpr float kUINoiseXTimeOffset = 0.0f;
	constexpr float kUINoiseYTimeOffset = 371.52f;
}

void UIShakeSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<UIComponent, UIShake>>();

	for (auto it : view)
	{
		ComponentHandle<UIShake> shake = a_chunk.GetComponent<UIShake>(it);
		ComponentHandle<UIComponent> ui = a_chunk.GetComponent<UIComponent>(it);

		shake->phaseElapsed += a_context.effectStepTime;

		// 振動中じゃなった場合初期位置に戻して抜ける
		if (!shake.Look().isShaking)
		{
			ui->uiPos.x = shake.Look().basePos.x;
			ui->uiPos.y = shake.Look().basePos.y;

			if (shake.Look().phaseElapsed >= shake.Look().maxStopTime)
			{
				shake->isShaking = true;
				shake->phaseElapsed = 0.0f;
				shake->shakeElapsed = 0.0f;
			}

			continue;
		}

		shake->shakeElapsed += a_context.effectStepTime;

		// 残り時間を出し、そこから進行度を取得
		float remaining = shake.Look().maxShakeTime - shake.Look().phaseElapsed;
		float progress = shake.Look().shakeElapsed / (shake.Look().shakeElapsed + std::max(remaining, 0.0f));

		// 演出が進むにつれて1倍からdecayRateに向けて振動力倍率を変化させる
		float powerRate = Lerp(
			1.0f,
			shake.Look().decayRate, 
			progress
			
		);

		// 振動用マップから揺れを取得
		float offsetX = Noise((shake.Look().shakeElapsed + kUINoiseXTimeOffset) * shake.Look().shakeAmplitude.x)
			* shake.Look().shakePower.x * powerRate;
		float offsetY = Noise((shake.Look().shakeElapsed + kUINoiseYTimeOffset) * shake.Look().shakeAmplitude.y)
			* shake.Look().shakePower.y * powerRate;

		// Uiの位置を起動
		ui->uiPos.x = shake.Look().basePos.x + offsetX;
		ui->uiPos.y = shake.Look().basePos.y + offsetY;

		// 終了したらリセット
		if (shake.Look().phaseElapsed >= shake.Look().maxShakeTime)
		{
			shake->isShaking = false;
			shake->phaseElapsed = 0.0f;
			shake->shakeElapsed = 0.0f;
			ui->uiPos.x = shake.Look().basePos.x;
			ui->uiPos.y = shake.Look().basePos.y;
		}
	}
}

// UIのふわふわ移動
void UIRailFlySystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<UIComponent, UIRailFly>>();

	for (auto it : view)
	{
		// コンポーネントを取得
		ComponentHandle<UIRailFly> fly = a_chunk.GetComponent<UIRailFly>(it);
		ComponentHandle<UIComponent> ui = a_chunk.GetComponent<UIComponent>(it);

		// 進行度を更新し、進行度に応じてふわふわする
		fly->flyProgress += a_context.effectStepTime * fly.Look().flySpeed;
		ui->uiPos.x = fly.Look().basePos.x;
		ui->uiPos.y = fly.Look().basePos.y + std::sinf(fly.Look().flyProgress) * fly.Look().flyPow;
	}
}


// UIの線形補完
void UILerpSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView posView = a_chunk.GetView<ComponentTypes<UIComponent, UIPosLerp>>();
	for (auto it : posView)
	{
		// 進行終了していたら抜ける
		ComponentHandle<UIPosLerp> posLerp = a_chunk.GetComponent<UIPosLerp>(it);
		if (posLerp.Look().progress >= 1.0f)
		{
			continue;
		}
		
		ComponentHandle<UIComponent> ui = a_chunk.GetComponent<UIComponent>(it);
		
		// 進行度を更新
		float newProgress = posLerp.Look().progress + a_context.effectStepTime / posLerp.Look().maxLerpTime;
		posLerp->progress = std::clamp(newProgress, 0.0f, 1.0f);
		// ui座標を更新
		ui->uiPos.x = Lerp(posLerp.Look().startPos.x, posLerp.Look().targetPos.x, posLerp.Look().progress);
		ui->uiPos.y = Lerp(posLerp.Look().startPos.y, posLerp.Look().targetPos.y, posLerp.Look().progress);
	}

	ComponentView scaleView = a_chunk.GetView<ComponentTypes<UIComponent, UIScaleLerp>>();
	for (auto it : scaleView)
	{
		// 進行終了していたら抜ける
		ComponentHandle<UIScaleLerp> scaleLerp = a_chunk.GetComponent<UIScaleLerp>(it);
		if (scaleLerp.Look().progress >= 1.0f) continue;

		ComponentHandle<UIComponent> ui = a_chunk.GetComponent<UIComponent>(it);

		// 進行度を更新
		float newProgress = scaleLerp.Look().progress + a_context.effectStepTime / scaleLerp.Look().maxLerpTime;
		scaleLerp->progress = std::clamp(newProgress, 0.0f, 1.0f);
		// ui座標を更新
		ui->uiScale.x = Lerp(scaleLerp.Look().startScale.x, scaleLerp.Look().targetScale.x, scaleLerp.Look().progress);
		ui->uiScale.y = Lerp(scaleLerp.Look().startScale.y, scaleLerp.Look().targetScale.y, scaleLerp.Look().progress);
	}
}

// ステージ開始演出専用の挙動
void StartUISystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<DropUI>>();

	for (auto it : view)
	{
		// Uiの落下演出待ち
		ComponentHandle<UIPosLerp> posLerp = a_chunk.GetComponent<UIPosLerp>(it);
		if (!posLerp.IsValid() || posLerp.Look().progress < 1.0f) continue;
		ComponentHandle<UIScaleLerp> scaleLerp = a_chunk.GetComponent<UIScaleLerp>(it);
		if (!scaleLerp.IsValid() || scaleLerp.Look().progress < 1.0f) continue;
		
		// 落下終了後該当コンポーネントを削除
		a_chunk.DeleteChunkComponent(it, UIPosLerp::kTypeId);
		a_chunk.DeleteChunkComponent(it, UIScaleLerp::kTypeId);

		// フェードで消える
		ComponentHandle<DropUI> drop = a_chunk.GetComponent<DropUI>(it);
		a_chunk.AddComponent(it, Component::FadeUI(FADE_DOWN, 0.02f));
		// 音が設定する場合鳴らす
		for (auto soundKey : drop.Look().playSounds)
		{
			PlaySound(LoadSound(soundKey.c_str()));
		}	
	}

}

// 音をコンポーネントを介して鳴らす
void SoundSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<SoundKey>>();
	for (auto it : view)
	{
		// コンポーネントを取得
		ComponentHandle<SoundKey> sound = a_chunk.GetComponent<SoundKey>(it);
		if (!sound.IsValid()) continue;

		// 待機中だった場合抜ける
		if(sound.Look().waitTime > 0.0f)
		{
			sound->waitTime -= a_context.deltaTime;
			continue;
		}

		// 音を再生
		std::string key = kSoundAssetPath + sound.Look().soundKey + ".mp3";
		PlaySound(LoadSound(key.c_str(), sound.Look().isLoop));
		a_chunk.DeleteChunkEntity(it);
	}
}


// テキストボックスの選択可能表記カーソル管理
void UITextBoxCursorSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<UITextBoxCursor, DeleteOnInput>>();

	for (auto it : view)
	{
		// 入力によるテキスト削除が待機中だった場合カーソルを表示しない
		const ComponentHandle<DeleteOnInput> deleteOnInput = a_chunk.GetComponent<DeleteOnInput>(it);
		if (deleteOnInput.Look().elapsedTime + a_context.deltaTime < deleteOnInput.Look().maxWaitTime)
		{
			continue;
		}

		// 生成するカーソル情報を取得
		const ComponentHandle<UITextBoxCursor> cursor = a_chunk.GetComponent<UITextBoxCursor>(it);

		// 情報に応じて作成
		a_chunk.AddComponent(it, UIComponent(
			cursor.Look().uiKey,
			cursor.Look().uiPos,
			cursor.Look().uiScale,
			0.0f
		));
		a_chunk.AddComponent(it, FadeUI(
			FADE_DOWN,
			cursor.Look().fadeSpeed,
			cursor.Look().fadeMin,
			cursor.Look().fadeMax
		));
		a_chunk.AddComponent(it, FadeChange(FADE_CHANGE_FLICKER));

		// 入力可能になった事を伝える音を鳴らす
		if (!cursor.Look().soundKey.empty())
		{
			std::string soundPath = kSoundAssetPath + cursor.Look().soundKey + ".mp3";
			PlaySound(LoadSound(soundPath.c_str()));
		}

		// 生成情報は削除する
		a_chunk.DeleteChunkComponent(it, UITextBoxCursor::kTypeId);
	}
}

// チュートリアルのテキスト生成
void CreateTutorialTextSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView createView = a_chunk.GetView<ComponentTypes<CreateTutorialWindow>>();

	for (auto it : createView)
	{
		ComponentHandle<CreateTutorialWindow> tutorial = a_chunk.GetComponent<CreateTutorialWindow>(it);
		// 開始まで待機
		if (tutorial.Look().waitTime > 0.0f)
		{
			tutorial->waitTime -= a_context.deltaTime;
			continue;
		}

		// UIを生成
		a_chunk.CreateNewEntity(
			UIComponent("TutorialWindow", float2(0.0f, -0.6f), float2(1.95f, 0.8f), 0.0f),
			DeleteOnInput("Select", kTutorialTextTime),
			ClearTarget(),
			AllActionStopper(),
			FadeUI(FADE_DOWN, 0.02f, 0.85f, 1.0f),
			FadeChange(FADE_CHANGE_FLICKER)

		);

		a_chunk.DeleteChunkEntity(it);

		// テキストを生成
		a_chunk.CreateNewEntity(
			UIComponent(tutorial.Look().textKey, float2(0.0f, -0.6f), float2(1.8f, 0.7f), 0.0f),
			DeleteOnInput("Select", kTutorialTextTime),
			ClearTarget(),
			AllActionStopper(),
			FadeUI(FADE_DOWN, 0.02f, 0.95f, 1.0f),
			FadeChange(FADE_CHANGE_FLICKER)
		);

		a_chunk.CreateNewEntity(
			UITextBoxCursor("LookOnMaker", float2(0.85f, -0.8f), float2(0.07f, 0.07f * 1.777f), 0.02f, 0.0f, 1.0f, "cursorselect"),
			DeleteOnInput("Select", kTutorialTextTime),
			ClearTarget(),
			AllActionStopper()
		);

		
	}

}

// 入力方向にターゲットがあるならtrue
bool IsTargetInInputDirection(int a_direction, float a_currentPos, float a_bestPos, float a_targetPos)
{
	if (a_direction == 0) return true;
	if (a_currentPos == a_targetPos) return false;

	int vectorSign = Sign(a_targetPos - a_currentPos);
	if (vectorSign != a_direction) return false;
	int bestSign = Sign(a_bestPos - a_targetPos);
	if (bestSign != a_direction) return false;
	return true;
}

// 毎回View作るとちょっと重いだろうから引数で受け取る
Entity GetNextTarget(Entity a_target, Chunk& a_chunk, ComponentView a_cursorView ,float2 a_direction)
{
	// 入力方法を確定
	if (std::abs(a_direction.x) < 0.3f)
	{
		a_direction.x = 0.0f;
	}
	if (std::abs(a_direction.y) < 0.3f)
	{
		a_direction.y = 0.0f;
	}
	int2 signDirection(Sign(a_direction.x), Sign(a_direction.y));


	// 現状選択されている選択ボックスを取得
	Entity bestEntity = a_target;
	ComponentHandle<SelectBox> currentBox = a_chunk.GetComponent<SelectBox>(a_target);

	// 入力方法から最適なボックスを取得
	float2 bestPos(100000.0f * signDirection.x, 100000.0f * signDirection.y);
	for (auto it : a_cursorView)
	{
		if (it == a_target) continue;

		ComponentHandle<SelectBox> targetBox = a_chunk.GetComponent<SelectBox>(it);

		if (!IsTargetInInputDirection(signDirection.x, currentBox.Look().pos.x, bestPos.x, targetBox.Look().pos.x))
		{
			continue;
		}

		if (!IsTargetInInputDirection(signDirection.y, currentBox.Look().pos.y, bestPos.y, targetBox.Look().pos.y))
		{
			continue;
		}
		

		// 代入
		bestEntity = it;
		bestPos = targetBox.Look().pos;
	}
	return bestEntity;
}

void PlayCursor(Entity a_target, Chunk& a_chunk, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize)
{
	// 選択先の選択時機能を取得する
	ComponentHandle<SelectPlayCommand> command = a_chunk.GetComponent<SelectPlayCommand>(a_target);

	// ステージ番号を決定する
	if (command.Look().flag & SELECT_SETSTAGE)
	{
		GameSystemResponse& gameResponse = dynamic_cast<GameSystemResponse&>(a_response);
		gameResponse.StageRequest(command.Look().stageIndex);
	}
	// チャンクを変更する
	if (command.Look().flag & SELECT_CHANGESCENE)
	{
		a_chunk.CreateNewEntity(
			ChunkChange(true, command.Look().sceneName),
			DelayChunkChange(command.Look().waitChangeScene)
		);
	}

	// エフェクトを再生する
	if (command.Look().flag & SELECT_CREATEEFFECT)
	{
		a_chunk.CreateNewEntity(
			CreateEffect(command.Look().effectType)
		);
	}

	// 音を鳴らす
	if(command.Look().flag & SELECT_PLAYSOUND)
	{
		a_chunk.CreateNewEntity(
			SoundKey(false, 0.0f, command.Look().soundName)
		);
	}

	// 全てのカーソルや選択ボックスを削除
	if (command.Look().flag & SELECT_ALLSELECT_DELETE)
	{
		ComponentView cursorView = a_chunk.GetView<ComponentTypes<SelectCursor>>();
		for (auto it : cursorView)
		{
			a_chunk.DeleteChunkEntity(it);
		}

		ComponentView boxView = a_chunk.GetView<ComponentTypes<SelectBox>>();
		for (auto it : boxView)
		{
			a_chunk.DeleteChunkEntity(it);
		}
	}

	// Jsonを読み込む
	if (command.Look().flag & SELECT_LOAD)
	{
		a_response.AddEntitySpawnRequest(SpawnRequest(command.Look().loadName, float3()));
	}
}

// カーソル選択
void CursorSelectSystem(Chunk& a_chunk, const SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize)
{
	ComponentView cursorView = a_chunk.GetView<ComponentTypes<SelectCursor>>();
	ComponentView targetView = a_chunk.GetView<ComponentTypes<SelectBox>>();

	// 入力を取得、コントローラーの左スティックを優先
	bool isUseleft = a_context.input.GetLeftAxis().magnitube >= a_context.input.GetKeyAxis().magnitube;
	const Axis& leftAxis = isUseleft
		? a_context.input.GetLeftAxis()
		: a_context.input.GetKeyAxis();
	float2 direction = float2(leftAxis.x, leftAxis.y);

	// 決定ボタンが押されているか
	bool isPlay = a_context.input.IsRegisterTrigger("Select");
	

	for (auto cursorIt : cursorView)
	{
		ComponentHandle<SelectCursor> cursor = a_chunk.GetComponent<SelectCursor>(cursorIt);
		if (!cursor.Look().isActiv) continue;
		
		// カーソル選択
		if (cursor.Look().coolTime > 0.0f)
		{
			float newCoolTime = cursor.Look().coolTime - a_context.deltaTime;
			newCoolTime = std::max(newCoolTime, 0.0f);
			cursor->coolTime = newCoolTime;
		}
		else if (leftAxis.magnitube != 0.0f)
		{
			// ターゲットを更新
			Entity nextTarget = GetNextTarget(cursor.Look().selectEntity, a_chunk, targetView, direction);
			if (nextTarget != cursor->selectEntity)
			{
				cursor->coolTime = cursor.Look().maxCoolTime;
				cursor->selectEntity = nextTarget;

				PlaySound(LoadSound("Assets/Sound/cursormove.mp3"));


				ComponentHandle<SelectBox> box = a_chunk.GetComponent<SelectBox>(nextTarget);
				ComponentHandle<UIComponent> ui = a_chunk.GetComponent<UIComponent>(cursorIt);
				ui->uiPos = box.Look().pos;
				ui->uiScale = box.Look().cursorScale;

			}
		}

		// 決定ボタン処理
		if (isPlay) PlayCursor(cursor.Look().selectEntity, a_chunk, a_response, a_aiManager, a_serialize);
	}


}

// 描画用デカールを更新
void DecalDrawSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<SectorDecal>>();

	for (auto it : view)
	{
		// デカールを取得
		ComponentHandle<SectorDecal> decal = a_chunk.GetComponent<SectorDecal>(it);
		if (decal.Look().remainingDrawTime <= 0.0f)
		{
			continue;
		}

		// 攻撃判定がまだ残っていた場合残り時間を消費しない
		ComponentHandle<SectorHitJudge> sector = a_chunk.GetComponent<SectorHitJudge>(it);
		if (sector.IsValid())
		{
			continue;
		}

		// 残存時間を計算
		decal->remainingDrawTime -= a_context.deltaTime;
		decal->remainingDrawTime = std::clamp(decal.Look().remainingDrawTime, 0.0f, decal.Look().maxDrawTime);
	}
}


// 入力がコントローラーかキーボードかに応じてUIを変える
void ControllerInputUISystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<ControllerInputUIReplace, UIComponent>>();

	// 入力を取得する
	const bool isConnected = a_context.input.IsUseController();

	for (auto it : view)
	{
		ComponentHandle<ControllerInputUIReplace> replaceUI = a_chunk.GetComponent<ControllerInputUIReplace>(it);
		if (!replaceUI.IsValid()) continue;

		ComponentHandle<UIComponent> ui = a_chunk.GetComponent<UIComponent>(it);
		if (!ui.IsValid()) continue;

		// 大きさとテクスチャを取得
		const std::string& targetKey = isConnected
			? replaceUI.Look().controllerUIKey
			: replaceUI.Look().keyboardUIKey;

		const float2& targetScale = isConnected
			? replaceUI.Look().controllerUIScale
			: replaceUI.Look().keyboardUIScale;

		// データが適切じゃなかった場合抜ける
		const bool hasTargetKey = !targetKey.empty();
		const bool hasTargetScale = targetScale.x != 0.0f || targetScale.y != 0.0f;
		if (!hasTargetKey && !hasTargetScale) continue;

		// 既に切り替えていたら変更しない
		const bool keyChanged = hasTargetKey && ui.Look().key != targetKey;
		const bool scaleChanged = hasTargetScale
			&& (ui.Look().uiScale.x != targetScale.x || ui.Look().uiScale.y != targetScale.y);
		if (!keyChanged && !scaleChanged) continue;

		// 変更
		if (keyChanged)
		{
			ui->key = targetKey;
		}
		if (scaleChanged)
		{
			ui->uiScale = targetScale;
		}
	}
}

void UpdateWaveSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<WaveShader>>();

	for (auto it : view)
	{
		ComponentHandle<WaveShader> wave = a_chunk.GetComponent<WaveShader>(it);
		wave->duration += a_context.deltaTime / 60.0f;
	}
}

void EffectSpawnerSystem(Chunk& a_chunk, const SystemContext& a_context)
{
	ComponentView view = a_chunk.GetView<ComponentTypes<EffectSpawnerComponent>>();

	for (auto it : view)
	{
		ComponentHandle<EffectSpawnerComponent> spawner = a_chunk.GetComponent<EffectSpawnerComponent>(it);

		spawner->count += a_context.deltaTime;
		if (spawner.Look().count < spawner.Look().wait)
		{
			continue;
		}

		// !!!New!!!
		a_chunk.CreateNewEntity(
			CreateEffect(spawner.Look().type)
		);

		spawner->count = 0.0f;
		const float u = (float)(std::rand() % 10001) / 10000.0f;
		spawner->wait = spawner.Look().freq + (u - 0.5f) * spawner.Look().range;
	}
}
