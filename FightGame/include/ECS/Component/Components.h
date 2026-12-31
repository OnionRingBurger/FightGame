#pragma once
#include <string>
#include <array>
#include <vector>
#include <limits>
#include <unordered_set>
#include <cstdlib>
#include "imgui.h"
#include "MathAssist.h"
#include "ECSTypes.h"
#include "TrailEffect.h"

// 座標系追加
#define TRANSFORM_COMPONENT(pos, rot, scale) \
	Position(pos), \
	Rotation((rot).x, (rot).y, (rot).z), \
	Scale((scale).x, (scale).y, (scale).z)

// 移動機能＋座標系追加
#define MOVE_AND_TRANSFORM_COMPONENT(pos, rot, scale) \
	Position(pos), \
	Rotation((rot).x, (rot).y, (rot).z), \
	Scale((scale).x, (scale).y, (scale).z), \
	Pose(), \
	MotionTransform(pos, rot), \
	FixedResult(), \
	MotionResult(), \
	EphemeralResult()
// コンポーネント展開マクロ
#define COMPONENT_TYPE_LIST(X) \
	X(PlayerTag) \
	X(EnemyTag) \
	X(DarkTag) \
	X(GoalTag) \
	X(CameraTag) \
	X(ItemTag) \
	X(LaserPointTag) \
	X(LaserOwnerTag) \
	X(LaserTag) \
	X(PlayerViewTag) \
	X(DontHitRayTag) \
	X(GunTag) \
	X(Position) \
	X(Rotation) \
	X(Scale) \
	X(LookLaserPoint) \
	X(InputMove) \
	X(InputRotato) \
	X(ShakingComponent) \
	X(PlayerWalkTimer) \
	X(EnemySpawner) \
	X(Timer) \
	X(LookComponent) \
	X(Velocity) \
	X(Force) \
	X(BoxCollider) \
	X(MoveForward) \
	X(ShooterComponent) \
	X(GhostAreaComponent) \
	X(OBBCollider) \
	X(TrackingWarp) \
	X(HitInfomation) \
	X(ChunkChange) \
	X(KeyChunkChange) \
	X(CreateEffect) \
	X(ZoomComponent) \
	X(ZoomMove) \
	X(DelayChunkChange) \
	X(FadeUI) \
	X(FadeChange) \
	X(OwnerComponent) \
	X(BulletComponent) \
	X(Camera) \
	X(CameraPoint) \
	X(FollowPosition) \
	X(FollowRotation) \
	X(Ray) \
	X(RayInfomation) \
	X(LifeTime) \
	X(TrailComponent) \
	X(ModelKey) \
	X(UIComponent) \
	X(SpriteComponent) \
	X(Poliline) \
	X(LeapPosComponent) \
	X(LeapRotComponent) \
	X(FlipComponent) \
	X(UIAngularSpeed) \
	X(Pose) \
	X(PosePosState) \
	X(PoseRotState) \
	X(RailComponent) \
	X(RailUser) \
	X(RailFly) \
	X(AngleLimitComponent) \
	X(DebugCameraTag) \
	X(DebugInputPos) \
	X(DebugInputRot) \
	X(EnemyShooter) \
	X(EnemyBulletTag) \
	X(HitPoint) \
	X(DeadState) \
	X(HPGaugeUI) \
	X(ShakeComponent) \
	X(AddDamageComponent) \
	X(SpriteAnimation) \
	X(ShotUI) \
	X(UVMove) \
	X(MotionTransform) \
	X(FixedResult) \
	X(MotionResult) \
	X(EphemeralResult) \
	X(Firework) \
	X(AlphaBlendComponent) \
	X(AngularVelocity) \
	X(SectorHitJudge) \
	X(PlayerAttackTag) \
	X(AttackHitRecord) \
	X(GroundedState) \
	X(ActionMask) \
	X(JumpAction) \
	X(WorldPower) \
	X(JumpPower) \
	X(AttackStatus) \
	X(AttackAction) \
	X(AttackWaitAction) \
	X(LookMove) \
	X(MoveInputResult) \
	X(InputSource) \
	X(EnemyAttackTag) \
	X(AttackTelegraph) \
	X(AttackStartupAction) \
	X(AttackInstance) \
	X(AIRole) \
	X(GuardAction) \
	X(GuardState) \
	X(ClearTarget) \
	X(EffectKey) \
	X(KnockbackAction) \
	X(InterferenceResult) \
	X(Name) \
	X(LookOnState) \
	X(LookOnAction)\
	X(AttackKeyLoad) \
	X(PhaseSpawner) \
	X(EfkEffectKey) \
	X(EntryAction) \
	X(BossTag) \
	X(UseGhostShader) \
	X(LookOnMarkerTag) \
	X(NullTargetTag) \
	X(SelectCursor) \
	X(SelectBox) \
	X(SelectPlayCommand) \
	X(CameraRigTag) \
	X(RigLookOn) \
	X(FollowLeap) \
	X(DebugEntityTag) \
	X(EfkEffectRuntime) \
	X(UIScaleLerp) \
	X(UIPosLerp) \
	X(DropUI) \
	X(OtherChunkChangeLock) \
	X(GameOverTarget) \
	X(SoundKey) \
	X(EfkEffectArea)\
	X(AllActionStopper)\
	X(CameraChangeEffect)\
	X(PlayerHeal) \
	X(DeleteOnInput) \
	X(LifeTimeEndEffect) \
	X(CameraMover) \
	X(SpawnJson) \
	X(TutorialSpawner) \
	X(CreateTutorialWindow) \
	X(UITextBoxCursor) \
	X(StageData) \
	X(UnlockStageEntity) \
	X(UIShake) \
	X(UIRailFly) \
	X(ControllerInputUIReplace) \
	X(Light) \
	X(UseShadowShader) \
	X(ModelRotatoVelocity) \
	X(SectorDecal) \
	X(CharacterAnimeKeys) \
	X(Animator) \
	X(EffectSpawnerComponent)

// ビットフラグ
using BitFlag = unsigned int;


// 探しやすいようにnamespaceで囲う、基本はusing namespaceを使う
namespace Component
{
	struct PlayerTag
	{
		static constexpr TypeID kTypeId = 0;
		static constexpr const char* kTypeName = "PlayerTag";
		static constexpr int kVersion = 0;

		PlayerTag() {};
	};

	struct EnemyTag
	{
		static constexpr TypeID kTypeId = 1;
		static constexpr const char* kTypeName = "EnemyTag";
		static constexpr int kVersion = 0;
		EnemyTag() {};
	};

	struct DarkTag
	{
		static constexpr TypeID kTypeId = 2;
		static constexpr const char* kTypeName = "DarkTag";
		static constexpr int kVersion = 0;
		DarkTag() {};
	};

	struct GoalTag
	{
		static constexpr TypeID kTypeId = 3;
		static constexpr const char* kTypeName = "GoalTag";
		static constexpr int kVersion = 0;
		GoalTag() {};
	};

	struct CameraTag
	{
		static constexpr TypeID kTypeId = 4;
		static constexpr const char* kTypeName = "CameraTag";
		static constexpr int kVersion = 0;
		CameraTag() {};
	};

	struct ItemTag
	{
		static constexpr TypeID kTypeId = 5;
		static constexpr const char* kTypeName = "ItemTag";
		static constexpr int kVersion = 0;
		ItemTag() {};
	};

	struct LaserPointTag
	{
		static constexpr TypeID kTypeId = 6;
		static constexpr const char* kTypeName = "LaserPointTag";
		static constexpr int kVersion = 0;
		LaserPointTag() {};
	};

	struct LaserOwnerTag
	{
		static constexpr TypeID kTypeId = 7;
		static constexpr const char* kTypeName = "LaserOwnerTag";
		static constexpr int kVersion = 0;
		LaserOwnerTag() {};
	};

	struct LaserTag
	{
		static constexpr TypeID kTypeId = 8;
		static constexpr const char* kTypeName = "LaserTag";
		static constexpr int kVersion = 0;
		LaserTag() {};
	};

	struct PlayerViewTag
	{
		static constexpr TypeID kTypeId = 9;
		static constexpr const char* kTypeName = "PlayerViewTag";
		static constexpr int kVersion = 0;
		PlayerViewTag() {};
	};

	struct DontHitRayTag
	{
		static constexpr TypeID kTypeId = 10;
		static constexpr const char* kTypeName = "DontHitRayTag";
		static constexpr int kVersion = 0;
		DontHitRayTag() = default;
	};

	struct GunTag
	{
		static constexpr TypeID kTypeId = 11;
		static constexpr const char* kTypeName = "GunTag";
		static constexpr int kVersion = 0;
		GunTag() = default;
	};

	// Entityの座標
	struct Position
	{
		static constexpr TypeID kTypeId = 12;
		static constexpr const char* kTypeName = "Position";
		static constexpr int kVersion = 1;

		float x;
		float y;
		float z;

		float3 stablePos;

		Position(float a_x, float a_y, float a_z)
			: x(a_x)
			, y(a_y)
			, z(a_z)
			, stablePos(x, y, z)
		{
		}

		Position(float3 a_pos)
			: x(a_pos.x)
			, y(a_pos.y)
			, z(a_pos.z)
			, stablePos(a_pos)
		{
		}

		Position()
			: Position(0.0f, 0.0f, 0.0f)
		{
		}
	};

	// Entityの角度
	struct Rotation
	{
		static constexpr TypeID kTypeId = 13;
		static constexpr const char* kTypeName = "Rotation";
		static constexpr int kVersion = 1;

		float pitch;
		float yaw;
		float roll;

		Rotation()
			: Rotation(0.0f, 0.0f, 0.0f)
		{
		}

		Rotation(float a_x, float a_y, float a_z)
			: pitch(a_x)
			, yaw(a_y)
			, roll(a_z)
		{
		}

		Rotation(float3 a_rot)
			: pitch(a_rot.x)
			, yaw(a_rot.y)
			, roll(a_rot.z)
		{
		}
	};

	// Entityの大きさ
	struct Scale
	{
		static constexpr TypeID kTypeId = 14;
		static constexpr const char* kTypeName = "Scale";
		static constexpr int kVersion = 0;

		float x;
		float y;
		float z;

		Scale()
			: Scale(0.0f, 0.0f, 0.0f)
		{
		}

		Scale(float a_x, float a_y, float a_z)
			: x(a_x)
			, y(a_y)
			, z(a_z)
		{
		}

		Scale(float3 a_scale)
			: x(a_scale.x)
			, y(a_scale.y)
			, z(a_scale.z)
		{
		}
	};

	// 持ち主の視点を取得し、レーザーとしてふるまうためのコンポーネント(旧ゲームにて使用)
	struct LookLaserPoint
	{
		static constexpr TypeID kTypeId = 15;
		static constexpr const char* kTypeName = "LookLaserPoint";
		static constexpr int kVersion = 0;

		Entity laserOwner;
		float minDistance;
		float3 offset;

		LookLaserPoint()
			: LookLaserPoint(kInvalidEntity, 0.0f, float3())
		{
		}

		LookLaserPoint(Entity a_laserOwner, float a_maxDistance, float3 a_offset)
			:laserOwner(a_laserOwner)
			, minDistance(a_maxDistance)
			, offset(a_offset)
		{
		}
	};

	// 移動入力を受け取るためのコンポーネント
	struct InputMove
	{
		static constexpr TypeID kTypeId = 16;
		static constexpr const char* kTypeName = "InputMove";
		static constexpr int kVersion = 0;

		float2 moveSpeed;

		InputMove()
			: InputMove(float2())
		{
		}

		InputMove(float2 a_moveSpeed)
			:moveSpeed(a_moveSpeed)
		{
		}
	};

	// 回転入力を受け取るためのコンポーネント
	struct InputRotato
	{
		static constexpr TypeID kTypeId = 17;
		static constexpr const char* kTypeName = "InputRotato";
		static constexpr int kVersion = 1;

		float2 mouseRotatoSpeed;
		float2 padRotatoSpeed;

		InputRotato()
			: InputRotato(float2(), float2())
		{
		}

		InputRotato(float2 a_mouseRotatoSpeed, float2 a_padRotatoSpeed)
			: mouseRotatoSpeed(a_mouseRotatoSpeed)
			, padRotatoSpeed(a_padRotatoSpeed)
		{
		}
	};

	// 振動の種類
	enum ShakingType
	{
		SHAKING_POSITION,
		SHAKING_MODEL,
		MAX_SHAKING
	};

	// 振動コンポーネント
	struct ShakingComponent
	{
		static constexpr TypeID kTypeId = 18;
		static constexpr const char* kTypeName = "ShakingComponent";
		static constexpr int kVersion = 0;

		bool isWait;
		float shankingDegree;
		float heightOffset;
		float shakingSpeed;
		float shakingDisplacement;
		ShakingType shakingType;

		ShakingComponent()
			: ShakingComponent(false, 0.0f, 0.0f, 0.0f, SHAKING_POSITION)
		{
		}

		ShakingComponent(bool a_isWait, float a_heightOffset, float a_shakingSpeed, float a_shakingDisplament, ShakingType a_shakingType)
			: shankingDegree(0.0f)
			, isWait(a_isWait)
			, heightOffset(a_heightOffset)
			, shakingSpeed(a_shakingSpeed)
			, shakingDisplacement(a_shakingDisplament)
			, shakingType(a_shakingType)
		{
		}
	};

	// プレイヤーの歩き機能(旧ゲームにて使用)
	struct PlayerWalkTimer
	{
		static constexpr TypeID kTypeId = 19;
		static constexpr const char* kTypeName = "PlayerWalkTimer";
		static constexpr int kVersion = 0;

		float maxTime;
		float time;
		PlayerWalkTimer()
			: PlayerWalkTimer(0.0f)
		{
		}

		PlayerWalkTimer(float a_maxTime)
			: maxTime(a_maxTime)
			, time(0.0f)
		{
		}
	};

	enum SpawnType
	{
		SPAWN_NORMAL_FORWARD_1,
		SPAWN_NORMAL_FORWARD_2,
		SPAWN_NORMAL_FORWARD_3,
		SPAWN_NORMAL_LEFT_1,
		SPAWN_NORMAL_RIGHT_1,
		SPAWN_BODYSLAM_FOWERD_1,
		SPAWN_BODYSLAM_FOWERD_2,
		SPAWN_STANDBY_LEFT_1,
		SPAWN_STANDBY_RIGHT_1,
		SPAWN_STANDBY_UP_1,
		SPAWN_SHOOTER_1,
		SPAWN_GROUP_1,
		MAX_SPAWN_TYPE,
	};

	enum UseSpawnEnemyFLAG
	{
		SPAWN_ENEMY_DEFAULT = 0,
		SPAWN_ENEMY_FORWARD = 1 << 0,
		SPAWN_ENEMY_SIDE = 1 << 1,
		SPAWN_ENEMY_BODYSLAM = 1 << 2,
		SPAWN_ENEMY_STANDBY = 1 << 3,
		SPAWN_ENEMY_SHOOTER = 1 << 4,
		SPAWN_ENEMY_GROUP = 1 << 5

	};
	
	// 旧ゲームの生成機能
	struct EnemySpawner
	{
		static constexpr TypeID kTypeId = 20;
		static constexpr const char* kTypeName = "EnemySpawner";
		static constexpr int kVersion = 0;

		float spawnTime;
		float maxSpawnTime;
		BitFlag flag;


		EnemySpawner()
			: EnemySpawner(0.0f, SPAWN_ENEMY_DEFAULT)
		{
		}

		EnemySpawner(float a_maxSpawnTime, BitFlag a_flag)
			: maxSpawnTime(a_maxSpawnTime)
			, spawnTime(a_maxSpawnTime)
			, flag(a_flag)
		{
		}
	};

	// タイマー
	struct Timer
	{
		static constexpr TypeID kTypeId = 21;
		static constexpr const char* kTypeName = "Timer";
		static constexpr int kVersion = 0;

		float time;
		float maxTime;

		Timer()
			: Timer(0.0f, 0.0f)
		{
		};

		Timer(float a_time, float a_maxTime)
			: time(a_time)
			, maxTime(a_maxTime)
		{
		};
	};

	// 対象の方向を向くコンポーネント
	struct LookComponent
	{
		static constexpr TypeID kTypeId = 22;
		static constexpr const char* kTypeName = "LookComponent";
		static constexpr int kVersion = 0;

		Entity target;
		LookComponent()
			: LookComponent(kInvalidEntity)
		{
		}

		LookComponent(Entity a_target)
			: target(a_target)
		{
		}
	};

	// Entityにかかる速度
	struct Velocity
	{
		static constexpr TypeID kTypeId = 23;
		static constexpr const char* kTypeName = "Velocity";
		static constexpr int kVersion = 0;

		float x;
		float y;
		float z;

		Velocity(float3 a_velocity)
			: x(a_velocity.x)
			, y(a_velocity.y)
			, z(a_velocity.z)
		{
		};

		Velocity(float a_x, float a_y, float a_z)
			: x(a_x)
			, y(a_y)
			, z(a_z)
		{
		}

		Velocity()
			: x(0.0f)
			, y(0.0f)
			, z(0.0f)
		{
		};
	};

	// Entityにかかる力
	struct Force
	{
		static constexpr TypeID kTypeId = 24;
		static constexpr const char* kTypeName = "Force";
		static constexpr int kVersion = 1;

		float3 force;
		// 減衰率
		float attenuation;

		Force(float3 a_force, float a_attenuation = 1.0f)
			: force(a_force)
			, attenuation(a_attenuation)
		{
		}

		Force()
			: Force(float3(0.0f, 0.0f, 0.0f), 1.0f)
		{
		}

	};

	// ボックス型の当たり判定
	struct BoxCollider
	{
		static constexpr TypeID kTypeId = 25;
		static constexpr const char* kTypeName = "BoxCollider";
		static constexpr int kVersion = 0;

		float3 offset;
		float3 collisionScale;

		BoxCollider()
			: BoxCollider(float3(), float3())
		{
		}

		BoxCollider(float3 a_offset, float3 a_collisionScale)
			: offset(a_offset)
			, collisionScale(a_collisionScale)
		{
		}
	};

	// 前方に移動する
	struct MoveForward
	{
		static constexpr TypeID kTypeId = 26;
		static constexpr const char* kTypeName = "MoveForward";
		static constexpr int kVersion = 0;

		float speed;
		// 減衰率
		float attenuation;

		MoveForward()
			: MoveForward(0.0f, 1.0f)
		{
		}

		MoveForward(float a_speed, float a_attenuation = 1.0f)
			: speed(a_speed)
			, attenuation(a_attenuation)
		{
		}
	};
	// 旧ゲームの射撃者コンポーネント
	struct ShooterComponent
	{
		static constexpr TypeID kTypeId = 27;
		static constexpr const char* kTypeName = "ShooterComponent";
		static constexpr int kVersion = 1;

		float shotSpeed;
		float shotTimer;
		float maxShotTimer;
		bool canShot;

		ShooterComponent()
			: ShooterComponent(0.0f, 0.0f)
		{
		}

		ShooterComponent(float a_shotSpeed, float a_maxShotTimer)
			: shotSpeed(a_shotSpeed)
			, shotTimer(a_shotSpeed)
			, maxShotTimer(a_maxShotTimer)
			, canShot(false)
		{
		}
	};

	// 幽霊シェーダーの表示範囲
	// この範囲内の幽霊はうっすら表示される。
	struct GhostAreaComponent
	{
		static constexpr TypeID kTypeId = 28;
		static constexpr const char* kTypeName = "GhostAreaComponent";
		static constexpr int kVersion = 0;

		float length;

		GhostAreaComponent()
			: GhostAreaComponent(0.0f)
		{
		}

		GhostAreaComponent(float a_length)
			: length(a_length)
		{
		}
	};


	enum OBB_FLAG
	{
		OBB_DEFAULT = 0,
		OBB_FIXED_PITCH = 1 << 0,
		OBB_FIXED_YAW = 1 << 1,
		OBB_FIXED_ROLL = 1 << 2,
		OBB_TRIGGER = 1 << 3,
		OBB_PushOutLocked = 1 << 4
	};

	// OBBの当たり判定
	struct OBBCollider
	{
		static constexpr TypeID kTypeId = 29;
		static constexpr const char* kTypeName = "OBBCollider";
		static constexpr int kVersion = 0;

		// ワールドの中心座標
		float3 center;
		float3 oldCenter;
		bool setOldCenter;

		// x,y,zの方向ベクトル
		std::array<float3, 3> axis;

		std::array<float3, 3> edges;

		BitFlag obbBitFlag;

		// 半径
		float3 half;

		OBBCollider(BitFlag a_flag = OBB_DEFAULT)
			: center(0.0f, 0.0f, 0.0f)
			, oldCenter(0.0f, 0.0f, 0.0f)
			, half(0.0f, 0.0f, 0.0f)
			, obbBitFlag(a_flag)
			, setOldCenter(false)
		{
			for (int i = 0; i < 3; i++)
			{
				axis[i] = float3();
			}

			for (int i = 0; i < 3; i++)
			{
				edges[i] = float3();
			}
		}
	};

	enum TRACKING_FLAG
	{
		TRACK_DEFAULT = 0,
		TRACK_FIXED_X = 1 << 0,
		TRACK_FIXED_Y = 1 << 1,
		TRACK_FIXED_Z = 1 << 2,
		TRACK_NONTRACK = 1 << 3
	};
	// 追従ワープ、一定距離離れると対象の位置にワープする
	struct TrackingWarp
	{
		static constexpr TypeID kTypeId = 30;
		static constexpr const char* kTypeName = "TrackingWarp";
		static constexpr int kVersion = 0;

		Entity targetEntity;
		float3 warpDis;
		float3 trackOffset;
		BitFlag flag;

		TrackingWarp()
			: TrackingWarp(kInvalidEntity, float3(), float3(), TRACK_DEFAULT)
		{
		}

		TrackingWarp(Entity a_targetEntity, float3 a_warpDis, float3 a_trackOffset, BitFlag a_flag)
			: targetEntity(a_targetEntity)
			, warpDis(a_warpDis)
			, trackOffset(a_trackOffset)
			, flag(a_flag)

		{
		}
	};

	// OBBでぶつかった際の押し出し種類
	enum InfoColliderType
	{
		DEFAULT,
		PUSHLOCKED,
		MAX_COLLIDER_TYPE,
		NONE_INFO
	};

	// OBBの衝突結果
	struct HitInfomation
	{
		static constexpr TypeID kTypeId = 31;
		static constexpr const char* kTypeName = "HitInfomation";
		static constexpr int kVersion = 0;

		struct HitResult
		{

			// ぶつかった相手
			Entity hitEntity;

			bool isSweep;

			// 法線移動
			float3 normal;
			// 深さ
			float depth;
			// スイープ用移動量
			float3 sweepMotion;
			// どのタイミングでヒットしたかを0~1の範囲で返す
			float normalizeHitTime;
			InfoColliderType otherType;

			HitResult()
				: HitResult(kInvalidEntity, false, float3(), 0.0f, float3(), 0.0f, DEFAULT)
			{
			}

			HitResult(
				Entity a_hitEntity,
				bool a_isSweep,
				float3 a_normal,
				float a_depth,
				float3 a_sweepMotion,
				float a_normalizeHitTime,
				InfoColliderType a_otherType)
				: hitEntity(a_hitEntity)
				, isSweep(a_isSweep)
				, normal(a_normal)
				, depth(a_depth)
				, sweepMotion(a_sweepMotion)
				, normalizeHitTime(a_normalizeHitTime)
				, otherType(a_otherType)
			{
			}
		};

		// OBBの判定のみの衝突結果
		struct TriggerResult
		{
			// 入ってきたEntity
			Entity triggerEntity;

			TriggerResult()
				: TriggerResult(kInvalidEntity)
			{
			}

			TriggerResult(Entity a_triggerEntity)
				: triggerEntity(a_triggerEntity)
			{
			}
		};

		std::vector<HitResult> hitResults;
		std::vector<TriggerResult> triggerResults;

		HitInfomation()
		{
		}
	};


	// チャンク切り替え先
	struct ChunkChange
	{
		static constexpr TypeID kTypeId = 32;
		static constexpr const char* kTypeName = "ChunkChange";
		static constexpr int kVersion = 0;

		bool isWait;
		std::string chunkType;

		ChunkChange()
			: ChunkChange(false, "")
		{
		}

		ChunkChange(bool a_isWait, std::string a_chunkType)
			: isWait(a_isWait)
			, chunkType(a_chunkType)
		{
		}
	};

	// キー入力によるチャンク切り替え
	struct KeyChunkChange
	{
		static constexpr TypeID kTypeId = 33;
		static constexpr const char* kTypeName = "KeyChunkChange";
		static constexpr int kVersion = 0;

		std::string key;
		float waitTime;

		KeyChunkChange()
			: KeyChunkChange("", 0.0f)
		{
		}

		KeyChunkChange(std::string a_key, float a_waitTime)
			: key(a_key)
			, waitTime(a_waitTime)
		{
		}
	};

	// 演出の種類
	enum EffectType
	{
		WHITEFADE_UP,
		WHITEFADE_CLEAR,
		WHITEMINIFADE_UP,
		WHITEMINIFADE_CLEAR,
		DARKFADE_UP,
		DARKFADE_CLEAR,
		SPEEDLINEFADE,
		SHOTFLASH,
		DAMAGE_EFFECT,
		DAMAGE_DIRECTION,
		BATTLESTART,
		GAMECLEAR,
		STAGE_CLEAR_MOVIE,
		WHITEWAVESTART,
		WHITEWAVEEND,
		THUNDER_FADE,
		EFFECT_NONE
	};
	// エフェクト生成
	struct CreateEffect
	{
		static constexpr TypeID kTypeId = 34;
		static constexpr const char* kTypeName = "CreateEffect";
		static constexpr int kVersion = 1;

		EffectType type;


		float2 posOffset;
		float angleOffset;

		float maxWaitTime;
		float duration;

		CreateEffect()
			: CreateEffect(WHITEFADE_UP)
		{
		}

		CreateEffect(EffectType a_type)
			: type(a_type)
			, posOffset()
			, angleOffset()
			, maxWaitTime(0.0f)
			, duration(0.0f)
		{
		}

		CreateEffect(EffectType a_type, float2 a_posOffset, float a_angleOffset, float a_maxWaitTime = 0.0f)
			: type(a_type)
			, posOffset(a_posOffset)
			, angleOffset(a_angleOffset)
			, maxWaitTime(a_maxWaitTime)
			, duration(0.0f)
		{

		}
	};

	// カメラのズーム
	struct ZoomComponent
	{
		static constexpr TypeID kTypeId = 35;
		static constexpr const char* kTypeName = "ZoomComponent";
		static constexpr int kVersion = 0;

		float zoom;
		float maxZoom;
		float minZoom;

		ZoomComponent()
			: ZoomComponent(0.0f)
		{
		}

		ZoomComponent(float a_zoom, float a_maxZoom = 100.0f, float a_minZoom = 1.0f)
			: zoom(a_zoom)
			, maxZoom(a_maxZoom)
			, minZoom(a_minZoom)
		{
		}
	};

	enum ZoomMoveType
	{
		ZOOMMOVE_DEFAULT,
		ZOOMMOVE_ZERORESET
	};
	// ズーム度を動かすためのコンポーネント
	struct ZoomMove
	{
		static constexpr TypeID kTypeId = 36;
		static constexpr const char* kTypeName = "ZoomMove";
		static constexpr int kVersion = 0;

		ZoomMoveType moveType;
		float zoomSpeed;
		float zoomF;

		ZoomMove()
			: ZoomMove(ZOOMMOVE_DEFAULT, 0.0f, 0.0f)
		{
		}

		ZoomMove(ZoomMoveType a_moveType, float a_zoomSpeed = 0.0f, float a_zoomF = 0.0f)
			: moveType(a_moveType)
			, zoomSpeed(a_zoomSpeed)
			, zoomF(a_zoomF)
		{
		}
	};

	// キー入力によるエフェクト生成
	struct EffectKey
	{
		static constexpr TypeID kTypeId = 37;
		static constexpr const char* kTypeName = "EffectKey";
		static constexpr int kVersion = 0;

		EffectType type;
		std::string key;
		bool isRecycling;

		EffectKey()
			: EffectKey(WHITEFADE_UP, "", false)
		{
		}

		EffectKey(EffectType a_type, std::string a_key, bool a_isRecycling = false)
			: type(a_type)
			, key(a_key)
			, isRecycling(a_isRecycling)
		{
		}
	};

	// チャンク変更を遅延させる
	struct DelayChunkChange
	{
		static constexpr TypeID kTypeId = 38;
		static constexpr const char* kTypeName = "DelayChunkChange";
		static constexpr int kVersion = 0;

		float maxDelayTime;
		float currentCount;

		DelayChunkChange()
			: DelayChunkChange(0.0f)
		{
		}

		DelayChunkChange(float a_maxDelayTime)
			: maxDelayTime(a_maxDelayTime)
			, currentCount(a_maxDelayTime)

		{
		}
	};

	enum FadeType
	{
		FADE_UP,
		FADE_DOWN,
	};

	// UIをフェードさせる
	struct FadeUI
	{
		static constexpr TypeID kTypeId = 39;
		static constexpr const char* kTypeName = "FadeUI";
		static constexpr int kVersion = 0;

		FadeType fadeType;
		float fadeSpeed;

		float progress;
		float min;
		float max;

		FadeUI()
			: FadeUI(FADE_UP, 0.0f, 0.0f, 1.0f)
		{
		}

		FadeUI(FadeType a_fadeType, float a_fadeSpeed, float a_min = 0.0f, float a_max = 1.0f)
			:fadeType(a_fadeType)
			, fadeSpeed(a_fadeSpeed)
			, progress(0.0f)
			, min(a_min)
			, max(a_max)
		{
		}

	};

	enum FadeChungeType
	{
		FADE_CHANGE_FLICKER
	};
	// フェード終了時に
	struct FadeChange
	{
		static constexpr TypeID kTypeId = 40;
		static constexpr const char* kTypeName = "FadeChange";
		static constexpr int kVersion = 0;

		FadeChungeType type;
		bool isWait;
		float maxCoolTime;
		float duration;

		FadeChange()
			: FadeChange(FADE_CHANGE_FLICKER, false, 0.0f, 0.0f)
		{
		}

		FadeChange(FadeChungeType a_type, bool a_isWait = false, float a_maxCoolTime = 0.0f, float a_startDuration = 0.0f)
			: type(a_type)
			, isWait(a_isWait)
			, maxCoolTime(a_maxCoolTime)
			, duration(a_startDuration)
		{
		}
	};

	// 持ち物として保持されるためのコンポーネント
	struct OwnerComponent
	{
		static constexpr TypeID kTypeId = 41;
		static constexpr const char* kTypeName = "OwnerComponent";
		static constexpr int kVersion = 0;

		Entity owner; // 自身を保持しているEntity

		OwnerComponent()
		{
			owner = kInvalidEntity;
		}
	};

	// 旧ゲームの弾コンポーネント
	struct BulletComponent
	{
		static constexpr TypeID kTypeId = 42;
		static constexpr const char* kTypeName = "BulletComponent";
		static constexpr int kVersion = 0;

		float damage;

		BulletComponent()
			: BulletComponent(0.0f)
		{
		}

		BulletComponent(float a_damage)
			: damage(a_damage)
		{
		}
	};

	// カメラ
	struct Camera
	{
		static constexpr TypeID kTypeId = 43;
		static constexpr const char* kTypeName = "Camera";
		static constexpr int kVersion = 0;

		// カメラの種類を増やす場合別コンポーネントに分ける
		size_t cameraPriority;

		float3 lookPosition;
		float3 upVector;

		float	fovy;		// 画角
		float	aspect;	//　アスペクト比
		float	nearCrip;		// ニアクリップ
		float	farCrip;		// ファークリップ

		Camera()
			: Camera(0, float3(0.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), 60.0f, 1.77777f, 0.05f, 1000.0f)
		{
		}

		Camera(size_t a_cameraPrioriy, float3 a_lookPosition, float3 a_upVector, float a_fovy, float a_aspect, float a_nearCrip, float a_farCrip)
			: cameraPriority(a_cameraPrioriy)
			, lookPosition(a_lookPosition)
			, upVector(a_upVector)
			, fovy(a_fovy)
			, aspect(a_aspect)
			, nearCrip(a_nearCrip)
			, farCrip(a_farCrip)
		{
		}
	};

	// カメラの追従点
	// 一番優先度が高い追従店についていく
	struct CameraPoint
	{
		static constexpr TypeID kTypeId = 44;
		static constexpr const char* kTypeName = "CameraPoint";
		static constexpr int kVersion = 1;

		size_t cameraPointPriority;
		float posLeapSpeed;
		float rotLeapSpeed;
		float3 posOffset;
		float3 rotOffset;

		CameraPoint()
			: CameraPoint(0, 0.0f, 0.0f)
		{
		}

		CameraPoint(size_t a_cameraPointPriority, float a_posLeapSpeed, float a_rotLeapSpeed, float3 a_posOffset = float3(), float3 a_rotOffset = float3())
			: cameraPointPriority(a_cameraPointPriority)
			, posLeapSpeed(a_posLeapSpeed)
			, rotLeapSpeed(a_rotLeapSpeed)
			, posOffset(a_posOffset)
			, rotOffset(a_rotOffset)
		{
		}
	};

	enum FollowPosFlag
	{
		FOLLOW_POS_DEFAULT = 0,
		FOLLOW_POS_FIXED_X = 1 << 0,
		FOLLOW_POS_FIXED_Y = 1 << 1,
		FOLLOW_POS_FIXED_Z = 1 << 2,
		FOLLOW_POS_LOCALOFFSET = 1 << 3,
		FOLLOW_POS_STATIBLE = 1 << 4
	};

	// 座標追従
	struct FollowPosition
	{
		static constexpr TypeID kTypeId = 45;
		static constexpr const char* kTypeName = "FollowPosition";
		static constexpr int kVersion = 0;

		Entity targetEntity;
		float3 positionOffset;
		BitFlag flag;


		FollowPosition()
			: FollowPosition(float3(), kInvalidEntity, FOLLOW_POS_DEFAULT)
		{
		}

		FollowPosition(float3 a_positionOffset, Entity a_targetEntity, BitFlag a_flag = FOLLOW_POS_DEFAULT)
			: positionOffset(a_positionOffset)
			, targetEntity(a_targetEntity)
			, flag(a_flag)
		{
		}

		FollowPosition(float x, float y, float z, Entity a_targetEntity, BitFlag a_flag = FOLLOW_POS_DEFAULT)
			: positionOffset(float3(x, y, z))
			, targetEntity(a_targetEntity)
			, flag(a_flag)
		{
		}
	};

	enum FollowRotFlag
	{
		FOLLOW_ROT_DEFAULT,
		FOLLOW_ROT_FIXED_X,
		FOLLOW_ROT_FIXED_Y,
		FOLLOW_ROT_FIXED_Z
	};

	// 角度追従
	struct FollowRotation
	{
		static constexpr TypeID kTypeId = 46;
		static constexpr const char* kTypeName = "FollowRotation";
		static constexpr int kVersion = 0;

		Entity targetEntity;
		float3 rotationOffset;
		BitFlag flag;

		FollowRotation()
			: FollowRotation(float3(), kInvalidEntity, FOLLOW_ROT_DEFAULT)
		{
		}

		FollowRotation(float3 a_rotationOffset, Entity a_targetEntity, BitFlag a_flag = FOLLOW_ROT_DEFAULT)
			: rotationOffset(a_rotationOffset)
			, targetEntity(a_targetEntity)
			, flag(a_flag)
		{
		}

		FollowRotation(float x, float y, float z, Entity a_targetEntity, BitFlag a_flag = FOLLOW_ROT_DEFAULT)
			: rotationOffset(float3(x, y, z))
			, targetEntity(a_targetEntity)
			, flag(a_flag)
		{
		}
	};

	// レイ
	struct Ray
	{
		static constexpr TypeID kTypeId = 47;
		static constexpr const char* kTypeName = "Ray";
		static constexpr int kVersion = 0;

		float3 rayOffset;

		Ray()
			: Ray(float3())
		{
		}

		Ray(float3 a_rayOffset)
			: rayOffset(a_rayOffset)
		{
		}

		Ray(float x, float y, float z)
			: rayOffset({ x, y, z })
		{
		}
	};

	// レイの命中結果
	struct RayInfomation
	{
		static constexpr TypeID kTypeId = 48;
		static constexpr const char* kTypeName = "RayInfomation";
		static constexpr int kVersion = 0;

		Entity rayOwner;
		Entity otherEntity;

		float3 rayHitPosition;
		float3 rayHitRotation;

		RayInfomation()
			: RayInfomation(kInvalidEntity, kInvalidEntity, float3(), float3())
		{
		}

		RayInfomation(Entity a_rayOwner, Entity a_otherEntity, float3 a_rayHitPosition, float3 a_rayHitRotation)
			: rayOwner(a_rayOwner)
			, otherEntity(a_otherEntity)
			, rayHitPosition(a_rayHitPosition)
			, rayHitRotation(a_rayHitRotation)
		{
		}
	};

	// 生存時間
	// 0になったら消滅する
	struct LifeTime
	{
		static constexpr TypeID kTypeId = 49;
		static constexpr const char* kTypeName = "LifeTime";
		static constexpr int kVersion = 0;

		float time;

		LifeTime()
			: LifeTime(0.0f)
		{
		}

		LifeTime(float a_time)
			: time(a_time)
		{
		}
	};


	enum ModelDrawType
	{
		MODEL_DRAW_DEFAULT = 0,
		MODEL_DRAW_SHADOW = 1 << 0,
		MODEL_DRAW_NOTDEPTH = 1 << 1,
		MODEL_DRAW_LOCAL_OFFSET = 1 << 2,
	};

	enum TrailTextureType
	{
		PlayerTrail,
		Enemy1Trail,
		Enemy2Trail,
		Enemy3Trail,
		Enemy4Trail,
		Enemy5Trail


	};

	// トレイル
	struct TrailComponent
	{
		static constexpr TypeID kTypeId = 50;
		static constexpr const char* kTypeName = "TrailComponent";
		static constexpr int kVersion = 0;

		TrailEffect::LineID id;
		float shrinkageRate;
		float size;
		float3 move;
		float offsetScale;
		TrailTextureType textureType;

		TrailComponent()
			: TrailComponent(TrailEffect::LINE_NONE, 0.0f, 0.0f, float3(), 0.0f, TrailTextureType::PlayerTrail)
		{
		}

		TrailComponent(TrailEffect::LineID a_id, float a_shrinkageRate, float a_size, float3 a_move, float a_offsetScale, TrailTextureType a_textureType)
			: id(a_id)
			, shrinkageRate(a_shrinkageRate)
			, size(a_size)
			, move(a_move)
			, offsetScale(a_offsetScale)
			, textureType(a_textureType)
		{
		}
	};

	// モデル
	struct ModelKey
	{
		static constexpr TypeID kTypeId = 51;
		static constexpr const char* kTypeName = "ModelKey";
		static constexpr int kVersion = 0;

		std::string key;
		float3 offset;
		float3 rotato;
		float3 defaultRotato;
		bool useAnime;
		BitFlag modelDrawFlag;

		ModelKey()
			: ModelKey("")
		{
		}

		ModelKey(std::string a_key, float3 a_offset = float3(), float3 a_rotato = float3(), BitFlag a_modelDrawFlag = MODEL_DRAW_DEFAULT, bool a_useAnime = false)
			: key(a_key)
			, offset(a_offset)
			, defaultRotato(a_rotato)
			, rotato(a_rotato)
			, modelDrawFlag(a_modelDrawFlag)
			, useAnime(a_useAnime)
		{
		}
	};

	// UI
	struct UIComponent
	{
		static constexpr TypeID kTypeId = 52;
		static constexpr const char* kTypeName = "UIComponent";
		static constexpr int kVersion = 3;

		std::string key;
		float2 uiPos;
		float2 uiScale;
		float uiRotation;
		float alpha;
		float2 uvPos;
		float2 uvScale;
		bool isActiv;
		// !!!New!!!
		size_t drawPriority;

		UIComponent()
			: UIComponent("", float2(), float2(), 0.0f, 1.0f)
		{
		}

		UIComponent(std::string a_key, float2 a_pos, float2 a_scale, float a_rotation, float a_alpha = 1.0f, float2 a_uvPos = { 0.0f, 0.0f }, float2 a_uvScale = { 1.0f, 1.0f }, bool a_isActiv = true, size_t a_drawPriority = 0)
			: key(a_key)
			, uiPos(a_pos)
			, uiScale(a_scale)
			, uiRotation(a_rotation)
			, alpha(a_alpha)
			, uvPos(a_uvPos)
			, uvScale(a_uvScale)
			, isActiv(a_isActiv)
			, drawPriority(a_drawPriority)
		{
		}
	};

	// スプライト
	struct SpriteComponent
	{
		static constexpr TypeID kTypeId = 53;
		static constexpr const char* kTypeName = "SpriteComponent";
		static constexpr int kVersion = 2;

		float3 offsetPos;
		float3 offsetRotation;
		bool isBillBoard;

		SpriteComponent()
			: SpriteComponent(float3(), float3(), false)
		{
		}

		SpriteComponent(float3 a_offsetPos, float3 a_offsetRotation, bool a_isBillBoard = false)
			: offsetPos(a_offsetPos)
			, offsetRotation(a_offsetRotation)
			, isBillBoard(a_isBillBoard)
		{
		}
	};


	// ポリライン(試作)
	struct Poliline
	{
		static constexpr TypeID kTypeId = 54;
		static constexpr const char* kTypeName = "Poliline";
		static constexpr int kVersion = 0;
		Poliline() = default;
	};

	// 座標線形補完コンポーネント
	struct LeapPosComponent
	{
		static constexpr TypeID kTypeId = 55;
		static constexpr const char* kTypeName = "LeapPosComponent";
		static constexpr int kVersion = 0;

		bool isActicv;
		float3 leapStartPos;
		float3 leapEndPos;
		float leapTime;
		float leapMaxTime;
		float leapRate;

		LeapPosComponent()
			: LeapPosComponent(false, float3(), float3(), 0.0f)
		{
		}

		LeapPosComponent(
			bool a_isActiv,
			float3 a_leapStartPos,
			float3 a_leapEndPos,
			float a_leapMaxTime)
			: isActicv(a_isActiv)
			, leapStartPos(a_leapStartPos)
			, leapEndPos(a_leapEndPos)
			, leapTime(0.0f)
			, leapMaxTime(a_leapMaxTime)
			, leapRate(0.0f)
		{
		}
	};

	// 角度線形補完コンポーネント
	struct LeapRotComponent
	{
		static constexpr TypeID kTypeId = 56;
		static constexpr const char* kTypeName = "LeapRotComponent";
		static constexpr int kVersion = 0;

		bool isActicv;
		float3 leapStartRot;
		float3 leapEndRot;
		float leapTime;
		float leapMaxTime;
		float leapRate;

		LeapRotComponent()
			: LeapRotComponent(false, float3(), float3(), 0.0f)
		{
		}

		LeapRotComponent(
			bool a_isActiv,
			float3 a_leapStartRot,
			float3 a_leapEndRot,
			float a_leapMaxTime)
			: isActicv(a_isActiv)
			, leapStartRot(a_leapStartRot)
			, leapEndRot(a_leapEndRot)
			, leapTime(0.0f)
			, leapMaxTime(a_leapMaxTime)
			, leapRate(0.0f)
		{
		}
	};

	// 反射コンポーネント
	struct FlipComponent
	{
		static constexpr TypeID kTypeId = 57;
		static constexpr const char* kTypeName = "FlipComponent";
		static constexpr int kVersion = 0;
		FlipComponent() = default;
	};

	// UI角回転速度
	struct UIAngularSpeed
	{
		static constexpr TypeID kTypeId = 58;
		static constexpr const char* kTypeName = "UIAngularSpeed";
		static constexpr int kVersion = 0;

		float speed;

		UIAngularSpeed()
			: UIAngularSpeed(0.0f)
		{
		}

		UIAngularSpeed(float a_speed)
			: speed(a_speed)
		{
		}
	};

	// 座標系決定時の一時登録先
	struct Pose
	{
		static constexpr TypeID kTypeId = 71;
		static constexpr const char* kTypeName = "Pose";
		static constexpr int kVersion = 0;

		float3 pos;
		float3 stablePos;

		float3 rot;

		Pose()
			: pos()
			, stablePos()
			, rot()
		{
		}
	};

	// 特殊座標移動のステート
	enum PosePosStateEnum
	{
		POSE_POS_NONE,
		POSE_POS_RAIL,
		POSE_POS_CAMERA,
		POSE_POS_FOLLOW,
		POSE_POS_LEAP,
		POSE_POS_DEBUGCAMERA,
	};
	// 特殊座標移動のステートコンポーネント
	// 主に処理タイミングの調整に使う
	struct PosePosState
	{
		static constexpr TypeID kTypeId = 72;
		static constexpr const char* kTypeName = "PosePosState";
		static constexpr int kVersion = 0;

		PosePosStateEnum state;

		PosePosState(PosePosStateEnum a_state)
			: state(a_state)
		{
		}

		PosePosState()
			: PosePosState(POSE_POS_NONE)
		{
		}
	};

	// 特殊角度移動のステート
	enum PoseRotStateEnum
	{
		POSE_ROT_NONE,
		POSE_ROT_LOOK,
		POSE_ROT_CAMERA,
		POSE_ROT_FOLLOW,
		POSE_ROT_DEBUGCAMERA,
		POSE_ROT_LOOKMOVE
	};

	// 特殊角度移動のステートコンポーネント
	// 主に処理タイミングの調整に使う
	struct PoseRotState
	{
		static constexpr TypeID kTypeId = 73;
		static constexpr const char* kTypeName = "PoseRotState";
		static constexpr int kVersion = 0;

		PoseRotStateEnum state;

		PoseRotState(PoseRotStateEnum a_state)
			: state(a_state)
		{
		}

		PoseRotState()
			: PoseRotState(POSE_ROT_NONE)
		{
		}
	};

	// 移動用レールコンポーネント
	// レールの現在進行度とそれに応じた座標を持ち、利用者側に追従してもらう形で使う
	struct RailComponent
	{
		static constexpr TypeID kTypeId = 76;
		static constexpr const char* kTypeName = "RailComponent";
		static constexpr int kVersion = 0;

		bool isActicv;
		float3 railStartPos;
		float3 railEndPos;
		float3 currentPos;
		float railTime;
		float railMaxTime;
		float railRate;

		RailComponent()
			: RailComponent(false, float3(), float3(), 0.0f)
		{
		}

		RailComponent(
			bool a_isActiv,
			float3 a_railStartPos,
			float3 a_railEndPos,
			float a_railMaxTime)
			: isActicv(a_isActiv)
			, railStartPos(a_railStartPos)
			, railEndPos(a_railEndPos)
			, currentPos(a_railStartPos)
			, railTime(0.0f)
			, railMaxTime(a_railMaxTime)
			, railRate(0.0f)
		{
		}
	};

	// レール使用者
	// 使用するレールを保持する
	struct RailUser
	{
		static constexpr TypeID kTypeId = 77;
		static constexpr const char* kTypeName = "RailUser";
		static constexpr int kVersion = 0;

		Entity targetRail;

		RailUser(Entity a_targetRail)
			: targetRail(a_targetRail)
		{
		}

		RailUser()
			: RailUser(kInvalidEntity)
		{
		}
	};

	// 上下の揺れ
	struct RailFly
	{
		static constexpr TypeID kTypeId = 79;
		static constexpr const char* kTypeName = "RailFly";
		static constexpr int kVersion = 0;

		float flyPow;
		float flyProgress;
		float flySpeed;

		RailFly()
			: RailFly(0.0f, 0.0f)
		{
		}

		RailFly(float a_flyPow, float a_flySpeed)
			: flyPow(a_flyPow)
			, flyProgress(0.0f)
			, flySpeed(a_flySpeed)
		{
		}
	};


	// 角度制限
	struct AngleLimitComponent
	{
		static constexpr TypeID kTypeId = 83;
		static constexpr const char* kTypeName = "AngleLimitComponent";
		static constexpr int kVersion = 1;

		bool isLimitX;
		bool isLimitY;

		float2 maxAngle;

		float2 minAngle;

		AngleLimitComponent()
			: AngleLimitComponent(false, false, 0.0f, 0.0f, 0.0f, 0.0f)
		{
		}

		AngleLimitComponent(bool a_isLimitX, bool a_isLimitY, float a_maxX, float a_minX, float a_maxY, float a_minY)
			: isLimitX(a_isLimitX)
			, isLimitY(a_isLimitY)
			, maxAngle(a_maxX, a_maxY)
			, minAngle(a_minX, a_minY)
		{
		}
	};

	// デバッグカメラ用タグ
	struct DebugCameraTag
	{
		static constexpr TypeID kTypeId = 84;
		static constexpr const char* kTypeName = "DebugCameraTag";
		static constexpr int kVersion = 0;

		DebugCameraTag() {};
	};


	struct DebugInputPos
	{
		static constexpr TypeID kTypeId = 87;
		static constexpr const char* kTypeName = "DebugInputPos";
		static constexpr int kVersion = 0;

		float2 moveSpeed;
		bool isInput;

		DebugInputPos()
			: DebugInputPos(float2())
		{
		}

		DebugInputPos(float2 a_moveSpeed)
			:moveSpeed(a_moveSpeed)
			, isInput(false)
		{
		}
	};

	struct DebugInputRot
	{
		static constexpr TypeID kTypeId = 88;
		static constexpr const char* kTypeName = "DebugInputRot";
		static constexpr int kVersion = 0;

		float2 rotatoSpeed;

		DebugInputRot()
			: DebugInputRot(float2())
		{
		}

		DebugInputRot(float2 a_rotatoSpeed)
			: rotatoSpeed(a_rotatoSpeed)
		{
		}
	};


	// 旧ゲームの敵射撃用コンポーネント
	struct EnemyShooter
	{
		static constexpr TypeID kTypeId = 90;
		static constexpr const char* kTypeName = "EnemyShooter";
		static constexpr int kVersion = 0;
		float shotTimer;
		float maxShotWaitTime;

		EnemyShooter(float a_maxShotWaitTimer)
			: shotTimer(a_maxShotWaitTimer)
			, maxShotWaitTime(a_maxShotWaitTimer)
		{
		}

		EnemyShooter()
			: shotTimer(0.0f)
			, maxShotWaitTime(0.0f)
		{

		}
	};

	// 旧ゲームの敵弾
	struct EnemyBulletTag
	{
		static constexpr TypeID kTypeId = 91;
		static constexpr const char* kTypeName = "EnemyBulletTag";
		static constexpr int kVersion = 0;
		EnemyBulletTag() {};
	};

	// HP
	struct HitPoint
	{
		static constexpr TypeID kTypeId = 92;
		static constexpr const char* kTypeName = "HitPoint";
		static constexpr int kVersion = 0;
		float maxHP;
		float currentHP;

		HitPoint(float a_maxHP)
			: maxHP(a_maxHP)
			, currentHP(a_maxHP)
		{
		}

		HitPoint(float a_maxHP, float a_currentHP)
			: maxHP(a_maxHP)
			, currentHP(a_currentHP)
		{
		}

		HitPoint()
			: HitPoint(0.0f)
		{
		}
	};

	// 死亡ステート
	// 最初はこれ単体であったが、今は他ステート解みあわせて使われている
	struct DeadState
	{
		static constexpr TypeID kTypeId = 93;
		static constexpr const char* kTypeName = "DeadState";
		static constexpr int kVersion = 0;
		bool isDead;

		DeadState(bool a_isDead = false)
			: isDead(a_isDead)
		{
		}

	};

	// HPゲージ
	// HPを保持している対象を保持しゲージを動かす
	struct HPGaugeUI
	{
		static constexpr TypeID kTypeId = 94;
		static constexpr const char* kTypeName = "HPGaugeUI";
		static constexpr int kVersion = 0;
		Entity target;
		float2 gaugePos;
		float2 gaugeScale;

		HPGaugeUI()
			: target(kInvalidEntity)
			, gaugePos()
			, gaugeScale()
		{

		}

		HPGaugeUI(Entity a_target, float2 a_gaugePos, float2 a_gaugeScale)
			: target(a_target)
			, gaugePos(a_gaugePos)
			, gaugeScale(a_gaugeScale)
		{
		}

	};

	enum ShakeType
	{
		SHAKE_DEFAULT,
		SHAKE_POW
	};

	// 振動機能
	struct ShakeComponent
	{
		static constexpr TypeID kTypeId = 95;
		static constexpr const char* kTypeName = "ShakeComponent";
		static constexpr int kVersion = 1;

		// 振動時間
		float shakeTime;
		// 振動の大きさ
		float3 shakePower;
		//! 振動の激しさ
		float3 shakeAmplitude;
		//! 経過時間
		float elapsedTime;
		//! 振動変化の最終倍率
		float decayRate;
		// 振動タイプ
		ShakeType type;

		ShakeComponent(float3 a_shakePower, float3 a_shakeAmplitude, float shakeTime, float a_decayRate, ShakeType a_type = SHAKE_DEFAULT)
			: shakePower(a_shakePower)
			, shakeAmplitude(a_shakeAmplitude)
			, shakeTime(shakeTime)
			, elapsedTime(0.0f)
			, decayRate(a_decayRate)
			, type(a_type)
		{
		}

		ShakeComponent() : ShakeComponent(float3(1.0f, 1.0f, 1.0f), float3(1.0f, 1.0f, 1.0f), 0.0f, 0.5f)
		{
		}
	};

	// 触れた場合ダメージを与えるコンポーネント
	// 攻撃判定等につけられる
	struct AddDamageComponent
	{
		static constexpr TypeID kTypeId = 97;
		static constexpr const char* kTypeName = "AddDamageComponent";
		static constexpr int kVersion = 0;

		float damageValue;

		AddDamageComponent(float a_damageValue)
			: damageValue(a_damageValue)
		{
		}

		AddDamageComponent()
			: AddDamageComponent(0.0f)
		{
		}

	};

	// スプライト
	// 他コンポーネントと組み合わせて動きなどを付けることが多い
	struct SpriteAnimation
	{
		static constexpr TypeID kTypeId = 98;
		static constexpr const char* kTypeName = "SpriteAnimation";
		static constexpr int kVersion = 0;

		int maxSprite;
		int nextSprite;
		int2 spriteUVCount;
		bool isLoop;
		float countStepTime;
		float maxCountStepTime;

		SpriteAnimation(int a_maxSprite, int2 a_spriteUVCount, bool a_isLoop, float a_maxCountStepTime, int a_startSprite = 0)
			: spriteUVCount(a_spriteUVCount)
			, maxSprite(a_maxSprite)
			, isLoop(a_isLoop)
			, maxCountStepTime(a_maxCountStepTime)
			, countStepTime(0)
			, nextSprite(a_startSprite)
		{
		}

		SpriteAnimation()
			: SpriteAnimation(1, int2(1, 1), false, 0, 0)
		{
		}
	};


	enum ShotUIType
	{
		SHOTUI_NONE = 0,
		SHOTUI_CANSHOT = 1 << 0, // 射撃可能時に描画されるUI
		SHOTUI_WAIT = 1 << 1, // 射撃待機時に描画されるUI
		SHOTUI_FADERESET_UP = 1 << 2, // 射撃状況変更時に透明度などがリセットされる
		SHOTUI_FADERESET_DOWN = 1 << 3
	};
	struct ShotUI
	{
		static constexpr TypeID kTypeId = 99;
		static constexpr const char* kTypeName = "ShotUI";
		static constexpr int kVersion = 0;

		BitFlag uiType;

		ShotUI(BitFlag a_uiType)
			: uiType(a_uiType)
		{
		}

		ShotUI()
			: ShotUI(SHOTUI_NONE)
		{
		}
	};

	// SpriteのUVを動かすコンポーネント
	struct UVMove
	{
		static constexpr TypeID kTypeId = 100;
		static constexpr const char* kTypeName = "UVMove";
		static constexpr int kVersion = 0;

		float2 moveSpeed;

		UVMove(float2 a_moveSpeed)
			: moveSpeed(a_moveSpeed)
		{
		}

		UVMove()
			: UVMove(float2(0.0f, 0.0f))
		{
		}
	};

	// 毎フレーム引き継ぐ自由移動
	struct MotionTransform
	{
		static constexpr TypeID kTypeId = 101;
		static constexpr const char* kTypeName = "MotionTransform";
		static constexpr int kVersion = 0;

		float3 motionPos;
		float3 motionRot;

		MotionTransform(float3 a_position, float3 a_rotation)
			: motionPos(a_position)
			, motionRot(a_rotation)
		{
		}

		MotionTransform()
			: MotionTransform(float3(0.0f, 0.0f, 0.0f), float3(0.0f, 0.0f, 0.0f))
		{
		}
	};


	// 固定座標のResult
	struct FixedResult
	{
		static constexpr TypeID kTypeId = 102;
		static constexpr const char* kTypeName = "FixedResult";
		static constexpr int kVersion = 0;

		float3 newPos;
		float3 newRot;

		FixedResult()
			: newPos(0.0f, 0.0f, 0.0f)
			, newRot(0.0f, 0.0f, 0.0f)
		{
		}
	};

	// 自由移動のResult
	struct MotionResult
	{
		static constexpr TypeID kTypeId = 103;
		static constexpr const char* kTypeName = "MotionResult";
		static constexpr int kVersion = 0;

		float3 posOffset;
		float3 rotOffset;

		bool isWarp;
		float3 warpPos;

		MotionResult()
			: posOffset(0.0f, 0.0f, 0.0f)
			, rotOffset(0.0f, 0.0f, 0.0f)
			, isWarp(false)
			, warpPos(0.0f, 0.0f, 0.0f)
		{
		}
	};

	// 1フレーム限りの移動Result
	struct EphemeralResult
	{
		static constexpr TypeID kTypeId = 104;
		static constexpr const char* kTypeName = "EphemeralResult";
		static constexpr int kVersion = 0;

		float3 posOffset;
		float3 rotOffset;

		EphemeralResult()
			: posOffset(0.0f, 0.0f, 0.0f)
			, rotOffset(0.0f, 0.0f, 0.0f)
		{
		}
	};

	enum FireworkType
	{
		FIREWORK_NONE = 0,
		FIREWORK_BURN = 1 << 0,
		FIREWORK_DROP = 1 << 1,
		FIREWORK_FLY = 1 << 2,
		FIREWORK_SHAKE = 1 << 3,
		FIREWORK_RETRO = 1 << 4,
		FIREWORK_INPUT_MOVE = 1 << 5,
		FIREWORK_INPUT_ANGLE = 1 << 6,
		FIREWORK_FISH = 1 << 7

	};

	// 課題で作った花火
	struct Firework
	{
		static constexpr TypeID kTypeId = 105;
		static constexpr const char* kTypeName = "Firework";
		static constexpr int kVersion = 0;

		BitFlag fireworkType;

		Firework(BitFlag flag)
		{
			fireworkType = flag;
		}

		Firework()
			: fireworkType(FIREWORK_NONE)
		{

		}
	};

	// アルファブレンドのシェーダー
	struct AlphaBlendComponent
	{
		static constexpr TypeID kTypeId = 106;
		static constexpr const char* kTypeName = "AlphaBlendComponent";
		static constexpr int kVersion = 0;

		std::string textureKey1;
		std::string textureKey2;

		AlphaBlendComponent(std::string a_textureKey1, std::string a_textureKey2)
			: textureKey1(a_textureKey1)
			, textureKey2(a_textureKey2)
		{
		}

		AlphaBlendComponent()
			:AlphaBlendComponent("", "")
		{
		}
	};

	// 角速度
	struct AngularVelocity
	{
		static constexpr TypeID kTypeId = 107;
		static constexpr const char* kTypeName = "AngularVelocity";
		static constexpr int kVersion = 0;

		float3 velocity;
		AngularVelocity(float3 a_velocity)
			: velocity(a_velocity)
		{
		}

		AngularVelocity()
			: AngularVelocity(float3(0.0f, 0.0f, 0.0f))
		{
		}
	};

	// 扇の当たり判定
	struct SectorHitJudge
	{
		static constexpr TypeID kTypeId = 108;
		static constexpr const char* kTypeName = "SectorHitJudge";
		static constexpr int kVersion = 0;

		// 扇の範囲
		float minLength;
		float maxLength;
		// 扇の角度
		float angle;
		// 上下方向への判定
		float maxHeight;
		float maxLowness;

		SectorHitJudge(float a_minLength, float a_maxLength, float a_angle, float a_maxHeight, float a_maxLowness)
			: minLength(a_minLength)
			, maxLength(a_maxLength)
			, angle(a_angle)
			, maxHeight(a_maxHeight)
			, maxLowness(a_maxLowness)
		{
		}

		SectorHitJudge()
			: SectorHitJudge(0.0f, 0.0f, 0.0f, 0.0f, 0.0f)
		{
		}
	};

	// プレイヤーの攻撃タグ
	struct PlayerAttackTag
	{
		static constexpr TypeID kTypeId = 109;
		static constexpr const char* kTypeName = "PlayerAttackTag";
		static constexpr int kVersion = 0;
		PlayerAttackTag() {};
	};

	// 可能な行動フラグ
	enum ActionFlag : BitFlag
	{
		ActionFlag_Move = 1 << 0,
		ActionFlag_Aim = 1 << 1,
		ActionFlag_Attack = 1 << 2,
		ActionFlag_Jump = 1 << 3,
		ActionFlag_Guard = 1 << 4,
		ActionFlag_KnockBack = 1 << 5,
		ActionFlag_LookMove = 1 << 6,
		ActionFlag_RotChange = 1 << 7,
		ActionFlag_EntryDuration = 1 << 8,
		ActionFlag_All = ActionFlag_Move | ActionFlag_Aim | ActionFlag_Attack | ActionFlag_Jump | ActionFlag_Guard | ActionFlag_KnockBack | ActionFlag_LookMove | ActionFlag_RotChange | ActionFlag_EntryDuration,
	};

	// 攻撃命中保存
	// 攻撃者とその攻撃者に対する被弾クールタイムを保持
	struct AttackHitRecord
	{
		static constexpr TypeID kTypeId = 110;
		static constexpr const char* kTypeName = "AttackHitRecord";
		static constexpr int kVersion = 0;

		std::unordered_map<Entity, float> entries;

		AttackHitRecord()
		{
		}
	};


	// 接地ステート
	// キャラクターのステートの一部
	struct GroundedState
	{
		static constexpr TypeID kTypeId = 111;
		static constexpr const char* kTypeName = "GroundedState";
		static constexpr int kVersion = 0;

		bool isGrounded;

		GroundedState(bool a_isGrounded = false)
			: isGrounded(a_isGrounded)
		{
		}
	};

	// 行動マスク
	// ステートやアクションから割り出された可能な行動を保持する
	struct ActionMask
	{
		static constexpr TypeID kTypeId = 112;
		static constexpr const char* kTypeName = "ActionMask";
		static constexpr int kVersion = 0;

		BitFlag allowed;

		ActionMask(BitFlag a_allowed = ActionFlag_All)
			: allowed(a_allowed)
		{
		}
	};

	// ジャンプ中のみ付与されるアクション
	struct JumpAction
	{
		static constexpr TypeID kTypeId = 113;
		static constexpr const char* kTypeName = "JumpAction";
		static constexpr int kVersion = 0;

		JumpAction() = default;
	};

	// 空間全体にかかる力
	struct WorldPower
	{
		static constexpr TypeID kTypeId = 114;
		static constexpr const char* kTypeName = "WorldPower";
		static constexpr int kVersion = 0;

		float3 power;
		float3 rate;

		WorldPower()
			: WorldPower(float3(0.0f, 0.0f, 0.0f), float3(0.0f, 0.0f, 0.0f))
		{
		}

		WorldPower(float3 a_power, float3 a_rate)
			: power(a_power)
			, rate(a_rate)
		{
		}
	};

	// ジャンプ力
	struct JumpPower
	{
		static constexpr TypeID kTypeId = 115;
		static constexpr const char* kTypeName = "JumpPower";
		static constexpr int kVersion = 0;

		float3 initialVelocity;

		JumpPower()
			: JumpPower(float3(0.0f, 0.0f, 0.0f))
		{
		}

		JumpPower(float3 a_initialVelocity)
			: initialVelocity(a_initialVelocity)
		{
		}
	};

	// 技1発分の定義構造体
	struct AttackPower
	{
		float minLength;
		float maxLength;
		float angle;
		float maxHeight;
		float maxLowness;
		float damageValue;
		float motionTime;
		float lifeTime;
		float3 followOffset;
		float waitTime;
		float startupTime;
		std::string sectorKey;
		bool endWithOwnerAction;


		AttackPower()
			: AttackPower(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, float3(), 0.0f, 0.0f, "", true)
		{
		}

		AttackPower(
			float a_minLength, // 最小射程
			float a_maxLength, // 最大射程
			float a_angle, // 角度
			float a_maxHeight, // 攻撃の上方向への範囲
			float a_maxLowness, // 攻撃の下方向への範囲
			float a_damageValue, // 火力
			float a_motionTime, // モーション時間、ここをすぎるとキャンセルできる
			float a_lifeTime, // 攻撃判定残存時間
			float3 a_followOffset = float3(), // オフセット追従するか
			float a_waitTime = 0.0f, // 攻撃前の待機時間
			float a_startupTime = 0.0f, // 攻撃の前隙
			std::string a_sectorKey = "", // Geometoryの範囲表示キー
			bool a_endWithOwnerAction = true // 攻撃者のモーション終了時に攻撃をキャンセルするか
			)
			: minLength(a_minLength)
			, maxLength(a_maxLength)
			, angle(a_angle)
			, maxHeight(a_maxHeight)
			, maxLowness(a_maxLowness)
			, damageValue(a_damageValue)
			, motionTime(a_motionTime)
			, lifeTime(a_lifeTime)
			, followOffset(a_followOffset)
			, waitTime(a_waitTime)
			, startupTime(a_startupTime)
			, sectorKey(std::move(a_sectorKey))
			, endWithOwnerAction(a_endWithOwnerAction)
		{
		}
	};


	// 攻撃情報を実装
	struct AttackStatus
	{
		static constexpr TypeID kTypeId = 116;
		static constexpr const char* kTypeName = "AttackStatus";
		static constexpr int kVersion = 0;

		std::vector<AttackPower> attackPowers;

		AttackStatus()
		{
		}

		// 構造体引数
		// float minLength; 最小射程
		// float maxLength; 最大射程
		// float angle; 角度
		// float maxHeight; 攻撃の上方向への範囲
		// float maxLowness; 攻撃の下方向への範囲
		// float damageValue; 火力
		// float motionTime; モーション時間、ここをすぎるとキャンセルできる
		// float lifeTime; 攻撃判定残存時間
		// float3 followOffset; オフセット追従するか
		// float waitTime; 攻撃前の待機時間
		// float startupTime;　攻撃の前隙
		// std::string a_sectorKey; Geometoryの範囲表示キー
		// bool a_endWithOwnerAction = true; 攻撃者のモーション終了時に攻撃をキャンセルするか
		explicit AttackStatus(std::vector<AttackPower> a_attackPowers)
			: attackPowers(std::move(a_attackPowers))
		{
		}
	};

	// 攻撃中にのみ付与されるアクション
	struct AttackAction
	{
		static constexpr TypeID kTypeId = 117;
		static constexpr const char* kTypeName = "AttackAction";
		static constexpr int kVersion = 0;

		Entity attackEntity;
		float elapsedTime;
		int attackIndex;
		float maxDuration;

		AttackAction()
			: AttackAction(kInvalidEntity, 0.0f, 0, 0.0f)
		{
		}

		AttackAction(Entity a_attackEntity, float a_elapsedTime = 0.0f)
			: AttackAction(a_attackEntity, a_elapsedTime, 0, 0.0f)
		{
		}

		AttackAction(Entity a_attackEntity, float a_elapsedTime, int a_attackIndex, float a_maxDuration)
			: attackEntity(a_attackEntity)
			, elapsedTime(a_elapsedTime)
			, attackIndex(a_attackIndex)
			, maxDuration(a_maxDuration)
		{
		}
	};

	// 攻撃発生時にのみ付与されるアクション
	struct AttackWaitAction
	{
		static constexpr TypeID kTypeId = 118;
		static constexpr const char* kTypeName = "AttackWaitAction";
		static constexpr int kVersion = 0;

		// 現在の継続時間
		float elapsedTime;
		// 最大待機時間
		float waitDuration;

		AttackWaitAction(float a_elapsedTime = 0.0f, float a_waitDuration = 0.0f)
			: elapsedTime(a_elapsedTime)
			, waitDuration(a_waitDuration)
		{
		}
	};

	// 移動入力方向を向くコンポーネント
	struct LookMove
	{
		static constexpr TypeID kTypeId = 119;
		static constexpr const char* kTypeName = "LookMove";
		static constexpr int kVersion = 0;

		float rotateSpeed;

		LookMove(float a_rotateSpeed = 0.0f)
			: rotateSpeed(a_rotateSpeed)
		{
		}
	};

	// 入力種類
	enum class InputOrigin
	{
		None = 0,
		Device = 1,
		AI = 2,
		Title = 3
	};

	// 移動入力結果
	// AIやプレイヤー入力などから受け取って使用する
	struct MoveInputResult
	{
		static constexpr TypeID kTypeId = 120;
		static constexpr const char* kTypeName = "MoveInputResult";
		static constexpr int kVersion = 0;

		float2 moveDir;
		float magnitube;
		bool isInput;
		// 攻撃アクション
		bool useAttack;
		int attackIndex;

		// 防御アクション
		bool useJump;
		bool useGuard;

		// カメラ操作
		bool moveCamera;
		float2 cameraDir;
		float cameraMagnitube;

		MoveInputResult()
			: moveDir()
			, magnitube(0.0f)
			, isInput(false)
			, useAttack(false)
			, attackIndex(0)
			, useJump(false)
			, useGuard(false)
			, moveCamera(false)
			, cameraDir()
			, cameraMagnitube(0.0f)
		{
		}
	};

	// 各入力元を保持するコンポーネント
	struct InputSource
	{
		static constexpr TypeID kTypeId = 121;
		static constexpr const char* kTypeName = "InputSource";
		static constexpr int kVersion = 0;

		InputOrigin move;
		InputOrigin attack;
		InputOrigin jump;
		InputOrigin guard;
		InputOrigin camera;

		InputSource(InputOrigin a_origin = InputOrigin::Device)
			: move(a_origin)
			, attack(a_origin)
			, jump(a_origin)
			, guard(a_origin)
			, camera(a_origin)
		{
		}

		InputSource(InputOrigin a_move, InputOrigin a_attack, InputOrigin a_jump, InputOrigin a_guard, InputOrigin a_camera)
			: move(a_move)
			, attack(a_attack)
			, jump(a_jump)
			, guard(a_guard)
			, camera(a_camera)
		{
		}
	};

	
	// 敵攻撃判定タグ
	struct EnemyAttackTag
	{
		static constexpr TypeID kTypeId = 122;
		static constexpr const char* kTypeName = "EnemyAttackTag";
		static constexpr int kVersion = 0;
		EnemyAttackTag() {};
	};

	// 攻撃前隙の表示用扇（判定は持たない。形状は SectorHitJudge と同型）
	struct AttackTelegraph
	{
		static constexpr TypeID kTypeId = 123;
		static constexpr const char* kTypeName = "AttackTelegraph";
		static constexpr int kVersion = 0;

		// 形状
		float minLength;
		float maxLength;
		float angle;
		float maxHeight;
		float maxLowness;
		// Geometoryの描画キー
		std::string sectorKey;

		AttackTelegraph(
			float a_minLength,
			float a_maxLength,
			float a_angle,
			float a_maxHeight,
			float a_maxLowness,
			std::string a_sectorKey = "")
			: minLength(a_minLength)
			, maxLength(a_maxLength)
			, angle(a_angle)
			, maxHeight(a_maxHeight)
			, maxLowness(a_maxLowness)
			, sectorKey(std::move(a_sectorKey))
		{
		}

		AttackTelegraph()
			: AttackTelegraph(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, "")
		{
		}
	};

	// 攻撃前隙アクション
	struct AttackStartupAction
	{
		static constexpr TypeID kTypeId = 124;
		static constexpr const char* kTypeName = "AttackStartupAction";
		static constexpr int kVersion = 0;

		float elapsedTime;
		float startupDuration;
		int attackIndex;
		// 削除できるよう判定表示Entityを保持
		Entity telegraphEntity;

		AttackStartupAction()
			: AttackStartupAction(0.0f, 0, kInvalidEntity)
		{
		}

		AttackStartupAction(
			float a_startupDuration,
			int a_attackIndex,
			Entity a_telegraphEntity)
			: elapsedTime(0.0f)
			, startupDuration(a_startupDuration)
			, attackIndex(a_attackIndex)
			, telegraphEntity(a_telegraphEntity)
		{
		}
	};

	// 攻撃判定
	struct AttackInstance
	{
		static constexpr TypeID kTypeId = 125;
		static constexpr const char* kTypeName = "AttackInstance";
		static constexpr int kVersion = 0;

		// 攻撃情報
		Entity owner;
		int attackIndex;
		bool connected;

		// 終了フラグ及び終了条件フラグ
		bool ended;
		bool endWithOwnerAction;

		// 継続時間
		float elapsedTime;
		float maxDuration;
		AttackInstance()
			: AttackInstance(kInvalidEntity, 0, 0.0f, true)
		{
		}

		AttackInstance(
			Entity a_owner,
			int a_attackIndex,
			float a_maxDuration,
			bool a_endWithOwnerAction = true)
			: owner(a_owner)
			, attackIndex(a_attackIndex)
			, connected(false)
			, ended(false)
			, elapsedTime(0.0f)
			, maxDuration(a_maxDuration)
			, endWithOwnerAction(a_endWithOwnerAction)
		{
		}
	};


	// AIの性格
	struct AIRole
	{
		static constexpr TypeID kTypeId = 126;
		static constexpr const char* kTypeName = "AIRole";
		static constexpr int kVersion = 0;

		// 距離による有利判定係数（得意間合い）
		float distFocus = 0.5f;
		// 様子見用・距離の遠さ係数
		float farnessPref = 0.5f;
		// 攻撃命中時の評価係数
		float hitSensitivity = 0.5f;
		// 方針連続時の減少係数、1.0f以下だと連続時に増加する
		float stanceStickiness = 0.5f;

		// 各方針の継続時の累乗倍率
		float probeContinuePowRate = 1.5f; // 継戦
		float holdContinuePowRate = 0.6f; // 様子見
		float escapeContinuePowRate = 2.5f; // 撤退

		// 有利距離用係数、攻撃命中係数、方針連続使用係数、様子見距離用係数
		AIRole(float a_distFocus, float a_hitSensitivity, float a_stanceStickiness, float a_farnessPref)
			: distFocus(a_distFocus)
			, farnessPref(a_farnessPref)
			, hitSensitivity(a_hitSensitivity)
			, stanceStickiness(a_stanceStickiness)
		{
		}

		AIRole()
			: AIRole(0.5f, 0.5f, 0.5f, 0.5f)
		{
		}
	};

	// ガード時に付与されるアクション
	struct GuardAction
	{
		static constexpr TypeID kTypeId = 127;
		static constexpr const char* kTypeName = "GuardAction";
		static constexpr int kVersion = 0;

		float currentGuardPower;
		float knockbackRate;
		Entity guardEffect;

		GuardAction(float a_guardPower, float a_knockbackRate, Entity a_guardEffect)
			: currentGuardPower(a_guardPower)
			, knockbackRate(a_knockbackRate)
			, guardEffect(a_guardEffect)
		{
		}

		GuardAction()
			: currentGuardPower(0.0f)
			, knockbackRate(1.0f)
			, guardEffect(kInvalidEntity)
		{

		}
	};
	
	// ガードの基となるステータス
	// ランタイムデータではなく常時保持する数値
	struct GuardState
	{
		static constexpr TypeID kTypeId = 128;
		static constexpr const char* kTypeName = "GuardState";
		static constexpr int kVersion = 1;
		float guardPower;
		float knockbackRate;
		GuardState()
			: guardPower(0.0f)
			, knockbackRate(1.0f)
		{

		}

		GuardState(float a_guardPower, float a_knockbackRate)
			: guardPower(a_guardPower)
			, knockbackRate(a_knockbackRate)
		{
		}
	};

	// クリア対象
	struct ClearTarget
	{
		static constexpr TypeID kTypeId = 129;
		static constexpr const char* kTypeName = "ClearTarget";
		static constexpr int kVersion = 0;

		ClearTarget() {};
	};

	// 名前コンポーネント
	// デバッグやプレファブ生成などで使われるが、ゲームロジックに含まれる事は現状ない
	struct Name
	{
		static constexpr TypeID kTypeId = 130;
		static constexpr const char* kTypeName = "Name";
		static constexpr int kVersion = 0;

		std::string name;

		Name(std::string a_name)
			: name(a_name)
		{

		}

		Name()
			: name("")
		{

		}
	};

	// ノックバック時に付与されるアクション
	struct KnockbackAction
	{
		static constexpr TypeID kTypeId = 131;
		static constexpr const char* kTypeName = "KnockbackAction";
		static constexpr int kVersion = 0;

		float2 moveDir;
		float speed;
		float maxKnockbackTime;
		float elapsedTime;

		KnockbackAction()
			: KnockbackAction(float2(), 0.0f, 0.0f, 0.0f)
		{
		}

		KnockbackAction(float2 a_moveDir, float a_speed, float a_maxKnockbackTime, float a_elapsedTime = 0.0f)
			: moveDir(a_moveDir)
			, speed(a_speed)
			, maxKnockbackTime(a_maxKnockbackTime)
			, elapsedTime(a_elapsedTime)
		{
		}
	};

	// 行動干渉結果コンポーネント(現状はノックバックのみ)
	struct InterferenceResult
	{
		static constexpr TypeID kTypeId = 132;
		static constexpr const char* kTypeName = "InterferenceResult";
		static constexpr int kVersion = 0;

		bool useKnockback;
		float2 knockBackDir;
		float knockbackTime;

		InterferenceResult()
			: useKnockback(false)
			, knockBackDir(float2(0.0f, 0.0f))
			, knockbackTime(0.0f)
		{
		}
	};

	// 幽霊シェーダー
	struct UseGhostShader
	{
		static constexpr TypeID kTypeId = 133;
		static constexpr const char* kTypeName = "UseGhostShader";
		static constexpr int kVersion = 0;

		UseGhostShader()
		{
		}
	};

	// ロックオンステート
	struct LookOnState
	{
		static constexpr TypeID kTypeId = 134;
		static constexpr const char* kTypeName = "LookOnState";
		static constexpr int kVersion = 0;

		float captureRadius;
		float releaseRadius;
		bool stickSwitchLatch;

		LookOnState()
			: LookOnState(6.8f, 7.8f)
		{
		}

		LookOnState(float a_captureRadius, float a_releaseRadius)
			: captureRadius(a_captureRadius)
			, releaseRadius(a_releaseRadius)
			, stickSwitchLatch(false)
		{
		}
	};

	// ロックオン時に付与されるアクション
	struct LookOnAction
	{
		static constexpr TypeID kTypeId = 135;
		static constexpr const char* kTypeName = "LookOnAction";
		static constexpr int kVersion = 1;

		Entity target;
		float3 finalRot;
		float targetCooltime;

		LookOnAction()
			: LookOnAction(kInvalidEntity, 0.0f)
		{
		}

		LookOnAction(Entity a_target, float a_targetCooltime)
			: target(a_target)
			, finalRot()
			, targetCooltime(a_targetCooltime)
		{
		}
	};

	// ロックオンマーカーのタグ
	struct LookOnMarkerTag
	{
		static constexpr TypeID kTypeId = 136;
		static constexpr const char* kTypeName = "LookOnMarkerTag";
		static constexpr int kVersion = 0;

		LookOnMarkerTag()
		{
		}
	};

	// FollowPosition等をしている際
	// 追従を付け外しする際にいちいち
	struct NullTargetTag
	{
		static constexpr TypeID kTypeId = 155;
		static constexpr const char* kTypeName = "NullTargetTag";
		static constexpr int kVersion = 0;

		NullTargetTag()
		{
		}
	};

	// 選択機能のカーソル
	struct SelectCursor
	{
		static constexpr TypeID kTypeId = 137;
		static constexpr const char* kTypeName = "SelectCursor";
		static constexpr int kVersion = 0;

		Entity selectEntity;
		bool isActiv;
		float coolTime;
		float maxCoolTime;

		SelectCursor()
			: selectEntity(kInvalidEntity)
			, isActiv(false)
			, coolTime(0.0f)
			, maxCoolTime(0.0f)
		{
		}

		SelectCursor(Entity a_selectEntity, bool a_isActiv, float a_maxCoolTime)
			: selectEntity(a_selectEntity)
			, isActiv(a_isActiv)
			, maxCoolTime(a_maxCoolTime)
			, coolTime(0.0f)
		{
		}
	};

	// 選択機能のボックス
	struct SelectBox
	{
		static constexpr TypeID kTypeId = 138;
		static constexpr const char* kTypeName = "SelectBox";
		static constexpr int kVersion = 0;

		float2 pos;
		float2 cursorScale;

		SelectBox()
			: SelectBox(float2(), float2())
		{
		}

		SelectBox(float2 a_pos, float2 a_cursorScale)
			: pos(a_pos)
			, cursorScale(a_cursorScale)
		{
		}
	};


	// カメラリグのタグ
	struct CameraRigTag
	{
		static constexpr TypeID kTypeId = 139;
		static constexpr const char* kTypeName = "CameraRigTag";
		static constexpr int kVersion = 0;

		CameraRigTag()
		{
		}
	};

	// ロックオン中だった場合カメラリグにつけるコンポーネント
	struct RigLookOn
	{
		static constexpr TypeID kTypeId = 140;
		static constexpr const char* kTypeName = "RigLookOn";
		static constexpr int kVersion = 0;

		RigLookOn()
		{
		}
	};

	// FollowPositionの挙動をLeap移動させるようにする
	struct FollowLeap
	{
		static constexpr TypeID kTypeId = 141;
		static constexpr const char* kTypeName = "FollowLeap";
		static constexpr int kVersion = 0;
		float3 followLeap;

		FollowLeap()
			: followLeap()
		{
		}

		FollowLeap(float3 a_followLeap)
			:followLeap(a_followLeap)
		{
		}
	};

	// シーン制作等で通常のEntityと制作用Entityを切り分けるためのタグ
	struct DebugEntityTag
	{
		static constexpr TypeID kTypeId = 142;
		static constexpr const char* kTypeName = "DebugEntityTag";
		static constexpr int kVersion = 0;

		DebugEntityTag()
		{
		}
	};

	// 攻撃を読み込んでComponentとして登録するためのキー
	struct AttackKeyLoad
	{
		static constexpr TypeID kTypeId = 143;
		static constexpr const char* kTypeName = "AttackKeyLoad";
		static constexpr int kVersion = 0;

		int size;
		std::vector<std::string> attackKeys;

		AttackKeyLoad()
			: size(0)
			, attackKeys()

		{
		}

		AttackKeyLoad(std::vector<std::string> a_attackKeys)
			: attackKeys(a_attackKeys)
			, size((int)a_attackKeys.size())
		{
		}
	};


	// フェーズ毎にPrefabを生成するスポナー
	struct PhaseSpawner
	{
		static constexpr TypeID kTypeId = 144;
		static constexpr const char* kTypeName = "PhaseSpawner";
		static constexpr int kVersion = 0;

		int size;
		std::vector<std::string> spawnName;

		PhaseSpawner()
			: size(0)
			, spawnName()

		{
		}

		PhaseSpawner(std::vector<std::string> a_spawnName)
			: spawnName(a_spawnName)
			, size((int)a_spawnName.size())
		{
		}
	};

	// Effekseerのエフェクト生成キー
	struct EfkEffectKey
	{
		static constexpr TypeID kTypeId = 145;
		static constexpr const char* kTypeName = "Effect";
		static constexpr int kVersion = 0;

		std::string handleId;
		bool isLoop;
		float waitTime;


		EfkEffectKey(std::string a_handleId, bool a_isLoop, float a_waitTime = 0.0f)
			: handleId(a_handleId)
			, isLoop(a_isLoop)
			, waitTime(a_waitTime)
		{
		};

		EfkEffectKey()
			: EfkEffectKey("", false, 0.0f)
		{

		}
	};

	// Effekseerのランタイムデータ
	struct EfkEffectRuntime
	{
		static constexpr TypeID kTypeId = 146;
		static constexpr const char* kTypeName = "EffectRuntime";
		static constexpr int kVersion = 0;

		Effekseer::Handle handle;
		bool isLoop;

		EfkEffectRuntime(Effekseer::Handle a_handle, bool a_isLoop)
			: handle(a_handle)
			, isLoop(a_isLoop)
		{
		}

		EfkEffectRuntime()
			: EfkEffectRuntime(Effekseer::Handle(), false)
		{
		}

	};

	// 登場アクション
	struct EntryAction
	{
		static constexpr TypeID kTypeId = 147;
		static constexpr const char* kTypeName = "EntryAction";
		static constexpr int kVersion = 0;

		float duration;
		float maxDuration;
		bool canPlayEffect;

		EntryAction(float a_maxDuration)
			: maxDuration(a_maxDuration)
			, duration(0.0f)
			, canPlayEffect(true)
		{
		}

		EntryAction()
			: EntryAction(0.0f)
		{
		}

	};

	// UIの大きさを線形移動させるコンポーネント
	struct UIScaleLerp
	{
		static constexpr TypeID kTypeId = 148;
		static constexpr const char* kTypeName = "UIScaleLerp";
		static constexpr int kVersion = 0;

		float progress;
		float maxLerpTime;
		float2 targetScale;
		float2 startScale;

		UIScaleLerp(float2 a_startScale, float2 a_targetScale, float a_maxLerpTime)
			: startScale(a_startScale)
			, targetScale(a_targetScale)
			, progress(0.0f)
			, maxLerpTime(a_maxLerpTime)
		{
		}

		UIScaleLerp()
			: UIScaleLerp(float2(), float2(), 0.0f)
		{
		}
	};

	// UIの座標を線形移動させるコンポーネント
	struct UIPosLerp
	{
		static constexpr TypeID kTypeId = 149;
		static constexpr const char* kTypeName = "UIPosLerp";
		static constexpr int kVersion = 0;

		float progress;
		float maxLerpTime;
		float2 targetPos;
		float2 startPos;

		UIPosLerp(float2 a_startPos, float2 a_targetPos, float a_maxLerpTime)
			: startPos(a_startPos)
			, targetPos(a_targetPos)
			, progress(0.0f)
			, maxLerpTime(a_maxLerpTime)
		{
		}

		UIPosLerp()
			: UIPosLerp(float2(), float2(), 0.0f)
		{
		}

	};

	// 画面手前から画面奥に落とす演出のUI
	struct DropUI
	{
		static constexpr TypeID kTypeId = 150;
		static constexpr const char* kTypeName = "StartUI";
		static constexpr int kVersion = 0;

		std::vector<std::string> playSounds;

		DropUI()
			: DropUI(std::vector<std::string>())
		{
		}

		DropUI(std::vector<std::string> a_playSounds)
			: playSounds(a_playSounds)
		{
		}
	};

	struct OtherChunkChangeLock
	{
		static constexpr TypeID kTypeId = 151;
		static constexpr const char* kTypeName = "OtherChunkChangeLock";
		static constexpr int kVersion = 0;
	};

	struct GameOverTarget
	{
		static constexpr TypeID kTypeId = 152;
		static constexpr const char* kTypeName = "GameOverTarget";
		static constexpr int kVersion = 0;
	};

	struct BossTag
	{
		static constexpr TypeID kTypeId = 153;
		static constexpr const char* kTypeName = "BossTag";
		static constexpr int kVersion = 0;

		BossTag()
		{
		}
	};

	struct SoundKey
	{
		static constexpr TypeID kTypeId = 154;
		static constexpr const char* kTypeName = "SoundEffect";
		static constexpr int kVersion = 0;


		bool isLoop;
		float waitTime;
		std::string soundKey;

		SoundKey()
			: SoundKey(false, 0.0f, "")
		{
		}

		SoundKey(bool a_isLoop,float a_waitTime, std::string a_soundKey)
			: isLoop(a_isLoop)
			, waitTime(a_waitTime)	
			, soundKey(a_soundKey)
		{
		}
	};

	struct EfkEffectArea
	{
		static constexpr TypeID kTypeId = 156;
		static constexpr const char* kTypeName = "EfkEffectArea";
		static constexpr int kVersion = 0;

		std::vector<std::string> spawnEffectKeys;
		std::vector<std::string> spawnSoundKeys;
		float spawnRadius;

		float spawnInteval;
		float currentDuration;
		float spawnSpeedupRate;


		EfkEffectArea(std::vector<std::string> a_spawnEffectKeys, std::vector<std::string> a_spawnSoundKeys,float a_spawnRadius, float a_spawnInteval, float a_spawnSpeedupRate)
			: spawnEffectKeys(a_spawnEffectKeys)
			, spawnSoundKeys(a_spawnSoundKeys)
			, spawnRadius(a_spawnRadius)
			, spawnInteval(a_spawnInteval)
			, currentDuration(0.0f) 
			, spawnSpeedupRate(a_spawnSpeedupRate)
		{
		}

		EfkEffectArea()
			: spawnRadius(0.0f)
			, spawnInteval(0.0f)
			, currentDuration(0.0f)
			, spawnSpeedupRate(0.0f)
		{
		}
	};

	struct LifeTimeEndEffect
	{
		static constexpr TypeID kTypeId = 157;
		static constexpr const char* kTypeName = "LifeTimeEndEffect";
		static constexpr int kVersion = 0;

		bool useSound;
		std::string soundKey;
		bool useEfkEffect;
		std::string efkEffectKey;

		LifeTimeEndEffect(bool a_useSound, std::string a_soundKey, bool a_useEfkEffect, std::string a_efkEffectKey)
			: useSound(a_useSound)
			, soundKey(a_soundKey)
			, useEfkEffect(a_useEfkEffect)
			, efkEffectKey(a_efkEffectKey)
		{
		}

		LifeTimeEndEffect()
			: LifeTimeEndEffect(false, "", false, "")
		{
		}
	};

	struct CameraMover
	{
		static constexpr TypeID kTypeId = 158;
		static constexpr const char* kTypeName = "CameraMover";
		static constexpr int kVersion = 0;

		Entity targetPoint;
		bool leapEnd;
		float leapProgress;
		float3 finalTargetPos;
		float3 finalTargetRot;

		CameraMover()
			: CameraMover(kInvalidEntity)
		{
		}

		CameraMover(Entity a_targetPoint)
			: targetPoint(a_targetPoint)
			, leapEnd(true)
			, leapProgress(1.0f)
			, finalTargetPos()
			, finalTargetRot()
		{

		}
	};

	struct AllActionStopper
	{
		static constexpr TypeID kTypeId = 159;
		static constexpr const char* kTypeName = "AllActionStopper";
		static constexpr int kVersion = 0;

		AllActionStopper()
		{
		}

	};

	struct CameraChangeEffect
	{
		static constexpr TypeID kTypeId = 160;
		static constexpr const char* kTypeName = "CameraChangeEffect";
		static constexpr int kVersion = 0;

		std::string effectKey;

		CameraChangeEffect(std::string a_effectKey)
			: effectKey(a_effectKey)
		{
		}

		CameraChangeEffect()
			: CameraChangeEffect("")
		{
		}
	};

	struct SpawnJson
	{
		static constexpr TypeID kTypeId = 161;
		static constexpr const char* kTypeName = "SpawnJson";
		static constexpr int kVersion = 0;
		std::string spawnKey;
		float currentDuration;
		float maxSpawnTime;
		float3 offset;


		SpawnJson(std::string a_spawnKey, float a_maxSpawnTime, float3 a_offset)
			: spawnKey(a_spawnKey)
			, currentDuration(0.0f)
			, maxSpawnTime(a_maxSpawnTime)
			, offset(a_offset)
		{
		}

		SpawnJson()
			: SpawnJson("", 0.0f, float3())
		{
		}
	};

	struct PlayerHeal
	{
		static constexpr TypeID kTypeId = 162;
		static constexpr const char* kTypeName = "PlayerHeal";
		static constexpr int kVersion = 0;

		bool isHealEnd;
		float healValue;

		PlayerHeal(float a_healValue)
			: healValue(a_healValue)
			, isHealEnd(false)
		{
		}

		PlayerHeal()
			: PlayerHeal(0.0f)
		{
		}
	};


	struct TutorialState
	{
		bool useStartMessage;
		std::string startMessageKey;
		bool useLoad;
		std::string load;
	};

	struct TutorialSpawner
	{
		static constexpr TypeID kTypeId = 163;
		static constexpr const char* kTypeName = "TutorialSpawner";
		static constexpr int kVersion = 0;

		int progress;
		std::vector<TutorialState> state;

		TutorialSpawner(std::vector<TutorialState> a_state)
			: state(a_state)
			, progress(0)
		{
		}

		TutorialSpawner()
			: TutorialSpawner(std::vector<TutorialState>{})
		{
		}


	};

	struct CreateTutorialWindow
	{
		static constexpr TypeID kTypeId = 164;
		static constexpr const char* kTypeName = "CreateTutorialWindow";
		static constexpr int kVersion = 0;

		std::string textKey;
		float waitTime;

		CreateTutorialWindow()
			: CreateTutorialWindow("", 0.0f)
		{
		}

		CreateTutorialWindow(std::string a_textKey, float a_waitTime)
			: textKey(a_textKey)
			, waitTime(a_waitTime)
		{
		}
	};

	enum UseSelectCommand
	{
		SELECT_NONE = 0,
		SELECT_CHANGESCENE = 1 << 0,
		SELECT_CREATEEFFECT = 1 << 1,
		SELECT_PLAYSOUND = 1 << 2,
		SELECT_ALLSELECT_DELETE = 1 << 3,
		SELECT_LOAD = 1 << 4,
		SELECT_HPHEAL = 1 << 5,
		SELECT_SETSTAGE = 1 << 6,

	};

	struct SelectPlayCommand
	{
		static constexpr TypeID kTypeId = 165;
		static constexpr const char* kTypeName = "SelectPlayCommand";
		static constexpr int kVersion = 1;

		BitFlag flag;

		std::string sceneName;
		float waitChangeScene;
		EffectType effectType;
		std::string soundName;
		std::string loadName;
		float healValue;
		int stageIndex;

		SelectPlayCommand()
			: SelectPlayCommand(SELECT_NONE, "", 0.0f, EFFECT_NONE, "", "", 0.0f, 1)
		{
		}

		SelectPlayCommand(
			BitFlag a_flag,
			std::string a_sceneName,
			float a_waitChangeScene,
			EffectType a_effectType,
			std::string a_soundName,
			std::string a_loadName,
			float a_healValue,
			int a_stageIndex
			)
			: flag(a_flag)
			, sceneName(a_sceneName)
			, waitChangeScene(a_waitChangeScene)
			, effectType(a_effectType)
			, soundName(a_soundName)
			, loadName(a_loadName)
			, healValue(a_healValue)
			, stageIndex(a_stageIndex)
		{ }
	};


	// キー入力に応じてEntityを削除する
	struct DeleteOnInput
	{
		static constexpr TypeID kTypeId = 166;
		static constexpr const char* kTypeName = "DeleteOnInput";
		static constexpr int kVersion = 0;

		std::string key;
		float maxWaitTime;
		float elapsedTime;

		DeleteOnInput()
			: DeleteOnInput("", 0.0f)
		{
		}

		DeleteOnInput(std::string a_key, float a_maxWaitTime)
			: key(a_key)
			, maxWaitTime(a_maxWaitTime)
			, elapsedTime(0.0f)
		{
		}
	};

	// テキストボックスの入力待ちカーソル生成情報
	struct UITextBoxCursor
	{
		static constexpr TypeID kTypeId = 167;
		static constexpr const char* kTypeName = "UITextBoxCursor";
		static constexpr int kVersion = 0;

		std::string uiKey;
		float2 uiPos;
		float2 uiScale;
		float fadeSpeed;
		float fadeMin;
		float fadeMax;
		std::string soundKey;

		UITextBoxCursor()
			: UITextBoxCursor("", float2(), float2(), 0.01f, 0.0f, 1.0f, "")
		{
		}

		UITextBoxCursor(
			std::string a_uiKey,
			float2 a_uiPos,
			float2 a_uiScale,
			float a_fadeSpeed,
			float a_fadeMin,
			float a_fadeMax,
			std::string a_soundKey
		)
			: uiKey(a_uiKey)
			, uiPos(a_uiPos)
			, uiScale(a_uiScale)
			, fadeSpeed(a_fadeSpeed)
			, fadeMin(a_fadeMin)
			, fadeMax(a_fadeMax)
			, soundKey(a_soundKey)
		{
		}
	};

	struct StageData
	{
		static constexpr TypeID kTypeId = 168;
		static constexpr const char* kTypeName = "StageData";
		static constexpr int kVersion = 0;
		int currentStageIndex;
		bool clearStageUnlock;
		int unlockStageIndex;

		StageData(int a_currentStageIndex, bool a_clearStageUnlock, int a_unlockStageIndex)
			: currentStageIndex(a_currentStageIndex)
			, clearStageUnlock(a_clearStageUnlock)
			, unlockStageIndex(a_unlockStageIndex)
		{
		}

		StageData()
			: StageData(0, false, 0)
		{
		}
	};

	struct UnlockStageEntity
	{
		static constexpr TypeID kTypeId = 169;
		static constexpr const char* kTypeName = "StageClear";
		static constexpr int kVersion = 0;
		// アンロックされている時用かどうか
		bool isUnlock;
		int stageIndex;
		UnlockStageEntity(bool a_isUnlock, int a_stageIndex)
			: isUnlock(a_isUnlock)
			, stageIndex(a_stageIndex)
		{
		}

		UnlockStageEntity()
			: UnlockStageEntity(false, 0)
		{
		}
	};

	struct GameEndFlag
	{
		static constexpr TypeID kTypeId = 170;
		static constexpr const char* kTypeName = "GameEndFlag";
		static constexpr int kVersion = 0;
	};

	struct UIShake
	{
		static constexpr TypeID kTypeId = 171;
		static constexpr const char* kTypeName = "UIShake";
		static constexpr int kVersion = 0;

		// UIの規定位置
		float2 basePos;
		// 揺れ幅
		float2 shakePower;
		// 揺れ出し出し幅
		float2 shakeAmplitude;
		// 揺れ時間
		float maxShakeTime;
		// 停止時間
		float maxStopTime;
		// 進行度
		float phaseElapsed;
		float shakeElapsed;
		bool isShaking;
		// 振動終了時の倍率
		float decayRate;

		UIShake(
			float2 a_basePos,
			float2 a_shakePower,
			float2 a_shakeAmplitude,
			float a_maxShakeTime,
			float a_maxStopTime,
			float a_decayRate)
			: basePos(a_basePos)
			, shakePower(a_shakePower)
			, shakeAmplitude(a_shakeAmplitude)
			, maxShakeTime(a_maxShakeTime)
			, maxStopTime(a_maxStopTime)
			, phaseElapsed(0.0f)
			, shakeElapsed(0.0f)
			, isShaking(true)
			, decayRate(a_decayRate)
		{
		}

		UIShake()
			: UIShake(float2(), float2(1.0f, 1.0f), float2(1.0f, 1.0f), 0.0f, 0.0f, 0.5f)
		{
		}
	};

	// UIの上下揺れ
	struct UIRailFly
	{
		static constexpr TypeID kTypeId = 172;
		static constexpr const char* kTypeName = "UIRailFly";
		static constexpr int kVersion = 0;

		// ベース地点
		float2 basePos;
		// 揺れ幅
		float flyPow;
		// 進行度
		float flyProgress;
		// 揺れ速度
		float flySpeed;

		UIRailFly(float2 a_basePos, float a_flyPow, float a_flySpeed)
			: basePos(a_basePos)
			, flyPow(a_flyPow)
			, flyProgress(0.0f)
			, flySpeed(a_flySpeed)
		{
		}

		UIRailFly()
			: UIRailFly(float2(), 0.0f, 0.0f)
		{
		}
	};

	// コントローラーとキーボード入力により切り替わるUI
	struct ControllerInputUIReplace
	{
		static constexpr TypeID kTypeId = 173;
		static constexpr const char* kTypeName = "ControllerInputUIReplace";
		static constexpr int kVersion = 0;

		std::string keyboardUIKey;
		std::string controllerUIKey;
		float2 keyboardUIScale;
		float2 controllerUIScale;

		ControllerInputUIReplace()
			: ControllerInputUIReplace("", "", float2(), float2())
		{
		}

		ControllerInputUIReplace(
			std::string a_keyboardUIKey,
			std::string a_controllerUIKey,
			float2 a_keyboardUIScale,
			float2 a_controllerUIScale)
			: keyboardUIKey(a_keyboardUIKey)
			, controllerUIKey(a_controllerUIKey)
			, keyboardUIScale(a_keyboardUIScale)
			, controllerUIScale(a_controllerUIScale)
		{
		}
	};

	// 影用ライト
	struct Light
	{
		static constexpr TypeID kTypeId = 174;
		static constexpr const char* kTypeName = "Light";
		static constexpr int kVersion = 0;

		float3 direction;
		float3 color;
		bool castShadow;

		Light()
			: Light(float3(-1.0f, -1.0f, -1.0f), float3(1.0f, 1.0f, 1.0f), true)
		{
		}

		Light(float3 a_direction, float3 a_color, bool a_castShadow)
			: direction(a_direction)
			, color(a_color)
			, castShadow(a_castShadow)
		{
		}
	};

	// 影シェーダー
	struct UseShadowShader
	{
		static constexpr TypeID kTypeId = 175;
		static constexpr const char* kTypeName = "UseShadowShader";
		static constexpr int kVersion = 0;

		UseShadowShader()
		{
		}
	};

	// モデルの回転速度
	struct ModelRotatoVelocity
	{
		static constexpr TypeID kTypeId = 176;
		static constexpr const char* kTypeName = "ModelRotatoVelocity";
		static constexpr int kVersion = 0;

		float3 velocity;

		ModelRotatoVelocity(float3 a_velocity)
			: velocity(a_velocity)
		{
		}

		ModelRotatoVelocity()
			: ModelRotatoVelocity(float3(0.0f, 0.0f, 0.0f))
		{
		}
	};

	// 扇形のデカール
	struct SectorDecal
	{
		static constexpr TypeID kTypeId = 177;
		static constexpr const char* kTypeName = "SectorDecal";
		static constexpr int kVersion = 0;

		// 扇の形
		float maxLength;
		float minLength;
		float angle;
		float drawHeight;
		float drawLowness;

		// 最大表示時間
		float maxDrawTime;
		// 残存時間
		float remainingDrawTime;

		// 攻撃者
		Entity attackInstance;

		// デカールのテクスチャ
		std::string decalTextureKey;

		SectorDecal(
			float a_maxLength,
			float a_minLength,
			float a_angle,
			float a_drawHeight,
			float a_drawLowness,
			float a_maxDrawTime,
			Entity a_attackInstance,
			std::string a_decalTextureKey)
			: maxLength(a_maxLength)
			, minLength(a_minLength)
			, angle(a_angle)
			, drawHeight(a_drawHeight)
			, drawLowness(a_drawLowness)
			, maxDrawTime(a_maxDrawTime)
			, remainingDrawTime(a_maxDrawTime)
			, attackInstance(a_attackInstance)
			, decalTextureKey(a_decalTextureKey)
		{
		}

		SectorDecal()
			: SectorDecal(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, kInvalidEntity, "")
		{
		}
	};

	// 波のシェーダー
	struct WaveShader
	{
		static constexpr TypeID kTypeId = 178;
		static constexpr const char* kTypeName = "WaveComponent";
		static constexpr int kVersion = 0;

		float duration;
		float power;
		float2 waveSize;
		float speed;
		float2 referencePos;

		WaveShader(float a_duration, float a_power, float2 a_waveSize, float a_speed, float2 a_referencePos)
			: power(a_power)
			, waveSize(a_waveSize)
			, speed(a_speed)
			, referencePos(a_referencePos)
		{
			duration = a_duration;
		}

		WaveShader()
			: WaveShader(0.0f, 0.0f, float2(), 0.0f, float2())
		{

		}
	};

	struct TitleSpawner
	{
		static constexpr TypeID kTypeId = 178;
		static constexpr const char* kTypeName = "WaveComponent";
		static constexpr int kVersion = 0;

		// 生成位置、生成数
		float3 spawnRange;
		int spawnCount;

		// 頻度
		float duration;
		float maxCooltime;


		TitleSpawner(float3 a_spawnRange, int a_spawnCount, float a_maxCooltime)
			: spawnRange(a_spawnRange)
			, spawnCount(a_spawnCount)
			, duration(0.0f)
			, maxCooltime(a_maxCooltime)
		{
		}

	};

	// キャラクターの行動に対応するアニメーションのキー
	struct CharacterAnimeKeys
	{
		static constexpr TypeID kTypeId = 179;
		static constexpr const char* kTypeName = "CharacterAnimeKeys";
		static constexpr int kVersion = 0;

		// 通常
		std::string idle;
		// 攻撃
		std::string lightAttack;
		std::string heavyAttack;
		// アクション
		std::string guard;
		std::string jump;
		// 被弾
		std::string damage;
		// 移動
		std::string move;

		CharacterAnimeKeys()
			: CharacterAnimeKeys(
				"",
				"",
				"",
				"",
				"",
				"",
				""
			)
		{
		}

		CharacterAnimeKeys(
			std::string a_idle,
			std::string a_lightAttack,
			std::string a_heavyAttack,
			std::string a_guard,
			std::string a_jump,
			std::string a_damage,
			std::string a_move
			)
			: idle(a_idle)
			, lightAttack(a_lightAttack)
			, heavyAttack(a_heavyAttack)
			, guard(a_guard)
			, jump(a_jump)
			, damage(a_damage)
			, move(a_move)
		{
		}

	};

	struct Animator
	{
		static constexpr TypeID kTypeId = 180;
		static constexpr const char* kTypeName = "Animator";
		static constexpr int kVersion = 0;

		// 通常状態のキー
		std::string idleKey;

		// 再生中のアニメーション
		std::string currentAnimation;
		float currentTime;

		// アニメーションリクエスト
		std::string request;
		// 通常アニメーション変更リクエスト
		std::string idleRequest;

		Animator()
			: idleKey()
			, currentAnimation()
			, request()
			, idleRequest()
			, currentTime(0.0f)
		{

		}
	};

	struct EffectSpawnerComponent
	{
		static constexpr TypeID kTypeId = 181;
		static constexpr const char* kTypeName = "EffectSpawnerComponent";
		static constexpr int kVersion = 0;

		// !!!New!!!
		EffectType type;
		float freq;
		float range;
		float wait;
		float count;

		EffectSpawnerComponent()
			: EffectSpawnerComponent(EFFECT_NONE, 0.0f, 0.0f)
		{
		}

		// !!!New!!!
		EffectSpawnerComponent(EffectType a_type, float a_freq, float a_range)
			: type(a_type)
			, freq(a_freq)
			, range(a_range)
			, wait(0.0f)
			, count(0.0f)
		{
			const float u = (float)(std::rand() % 10001) / 10000.0f;
			wait = freq + (u - 0.5f) * range;
		}
	};

};


using namespace Component;

//class ComponentsAPI
//{
//
//private:
//	std::map<TypeID, std::string> map;
//	ComponentsAPI()
//	{
//#define ADDMAP(T) map.insert({T::kTypeId, T::kTypeName});
//		COMPONENT_TYPE_LIST(ADDMAP);
//	}
//
//
//public:
//	ComponentsAPI(ComponentsAPI&) = delete;
//	ComponentsAPI& operator=(ComponentsAPI&) = delete;
//	ComponentsAPI(ComponentsAPI&&) = delete;
//	ComponentsAPI& operator=(ComponentsAPI&&) = delete;
//
//	static std::string IDToName(TypeID id)
//	{
//		static ComponentsAPI api;
//		std::string ret;
//		if (api.map.find(id) != api.map.end())
//		{
//			return api.map.at(id);
//		}
//		return "None";
//	}
//};

template<typename T>
inline void CreateImGuiValue(std::string name, T& value, const T& valueDefault) 
{
	ImGui::Text(name.c_str()); 
}

inline void CreateImGuiValue(std::string name, std::string& value, const std::string& valueDefault)
{
	char* newString = new char[100]();
	value.copy(newString, 100);
	ImGui::InputText(name.c_str(), newString, 100);
	value = newString;
	delete[] newString;
}


inline void CreateImGuiValue(std::string name, float& value, const float& valueDefault)
{
	ImGui::InputFloat(name.c_str(), &value);
}

inline void CreateImGuiValue(std::string name, int& value, const int& valueDefault)
{
	ImGui::InputInt(name.c_str(), &value);
}

inline void CreateImGuiValue(std::string name, size_t& value, const size_t& valueDefault)
{
	int input = (int)value;
	ImGui::InputInt(name.c_str(), &input);
	value = (size_t)input;
}

inline void CreateImGuiValue(std::string name, bool& value, const bool& valueDefault)
{
	ImGui::Checkbox(name.c_str(), &value);
}





inline void CreateImGuiEntity(std::string name, Entity& entity)
{
	ImGui::Text(name.c_str());
}