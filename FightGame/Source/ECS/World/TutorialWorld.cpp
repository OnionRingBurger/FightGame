#include "TutorialWorld.h"
#include "Components.h"
#include "System.h"
#include "Sound.h"
#include "GameData.h"
#include "json.hpp"
#include "DebugConsole.h"
#include "ComponentsSerialize.h"
#include "AI.h"
#include "Defines.h"
#include "Geometory.h"
#include "SystemAssist.h"

#include <fstream>

TutorialWorld::TutorialWorld(IModelCacheAcquisition& a_modelCache, IUICacheAcquisition& a_uiCache, IEffectCacheAcquisition& a_effectCache, IAnimationCacheAcquisition& a_animationCache, std::function<void(int)> a_tutorialRequest, std::function<void(std::string)> a_worldRequest, Input& a_input, ComponentsSerialize& a_serialize, PrefabManager& a_prefabManager)
	: World(a_modelCache,
		a_uiCache,
		a_effectCache,
		a_animationCache,
		a_tutorialRequest,
		a_input,
		a_serialize,
		a_prefabManager
	)
	, worldRequest(a_worldRequest)
{
	AddGameBind(a_input);
}

void TutorialWorld::InitAI(AIManager& a_aiManager)
{
	std::unique_ptr<BehaviorTree> bt = std::make_unique<BehaviorTree>();
	RootNode& root = bt->GetRoot();

	std::unique_ptr<ReactiveSelector> fightSelector = std::make_unique<ReactiveSelector>();

	fightSelector->AddNode(std::make_unique<InAttackRangeDecorator>(std::make_unique<UseAttackAction>()));
	fightSelector->AddNode(std::make_unique<ChasePlayerAction>(1.0f));

	std::unique_ptr<ReactiveSelector> neutralSelector = std::make_unique<ReactiveSelector>();
	neutralSelector->AddNode(std::make_unique<InAttackRangeDecorator>(std::make_unique<UseAttackAction>()));
	neutralSelector->AddNode(std::make_unique<ChasePlayerAction>(0.6f));


	std::unique_ptr<ReactiveSelector> guardSelector = std::make_unique<ReactiveSelector>();
	guardSelector->AddNode(std::make_unique<GuardNode>());


	std::unique_ptr<StanceNode> stance = std::make_unique<StanceNode>(
		std::move(guardSelector),
		std::move(fightSelector),
		std::move(neutralSelector)
	);

	root.AddNode(std::move(stance));

	a_aiManager.RegisterTree("Enemy", std::move(bt));
}

void TutorialWorld::InitChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize)
{
	// トレイルを登録
	TrailInitSystem(a_chunk, a_context);



	// 物理挙動の結果に基づいてキャラクターのステートを決定する
	GroundedSystem(a_chunk, a_context);
	CharacterActionMaskSystem(a_chunk, a_context);

	// Pose系の処理を行う

	InputMoveSystem(a_chunk, a_context); //oo
	InputRotatoSystem(a_chunk, a_context);  //oo
	FlipSystem(a_chunk, a_context); //oo
	LookSystem(a_chunk, a_context); //oo
	MoveForwardSystem(a_chunk, a_context); //oo
	LeapSystem(a_chunk, a_context);//oo
	ShakingSystem(a_chunk, a_context); //oo
	TrackingWarpSystem(a_chunk, a_context);//oo
	RailSystem(a_chunk, a_context);
	FlySystem(a_chunk, a_context);
	ShakeSystem(a_chunk, a_context);
	PoseSystem(a_chunk, a_context);

	ResetConsoleSystem(a_chunk, a_context);

	// 追従などの遅延系処理
	LookMoveSystem(a_chunk, a_context);
	FollowTransformSystem(a_chunk, a_context);//o
	CameraMoveSystem(a_chunk, a_context);//oo
	LatePoseSystem(a_chunk, a_context);
	// Transform適用
	TransformSystem(a_chunk, a_context);

	EnemyAttackLoadSystem(a_chunk, a_context);

	// リザルトなどをリセット
	ResetSystem(a_chunk, a_context);
}

Chunk TutorialWorld::CreateNewChunk(AIManager& a_aiManager)
{
	Chunk newChunk;

	RegisterAllAttackSectorsFromAttackData(kSectorVertexCount);

	Entity player = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, 65.5f, -5.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		ModelKey("Box"),
		InputSource(InputOrigin::Device),
		InputMove(kPlayerMoveSpeed),
		MoveInputResult(),
		PlayerTag(),
		Firework(FIREWORK_NONE),
		GroundedState(),
		DeadState(),
		ActionMask(),
		Velocity(),
		Force(),
		BoxCollider(float3(0.0f, 0.0f, 0.0f), float3(1.0f, 1.0f, 1.0f)),
		OBBCollider(),
		HitInfomation(),
		JumpPower(float3(0.0f, 20.0f / 60.0f, 0.0f)),
		AttackKeyLoad({ "Player1Attack1", "Player1Attack2" }),
		LookMove(800.0f / 60.0f),
		PoseRotState(POSE_ROT_LOOKMOVE),
		HitPoint(15.0f),
		AttackHitRecord(),
		GuardState(0.2f, 3.0f),
		Name("Player"),
		InterferenceResult(),
		GhostAreaComponent(1.4f),
		LookOnState(7.0f, 7.8f),
		AlphaBlendComponent("Red", "Red"),
		EntryAction(120.0f),
		GameOverTarget(),
		TrailComponent(TrailEffect::LINE_NONE, 0.9f, 0.5f, float3(0.0f, 0.002f, 0.0f), 0.0f, TrailTextureType::PlayerTrail)
	);

	//Geometory::RegisterSector("Player1Attack1", 0.0f, 1.7f, 160.0f, 0.5f, 0.5f, kSectorVertexCount);
	//Geometory::RegisterSector("Player1Attack2", 0.0f, 6.2f, 60.0f, 0.5f, 0.5f, kSectorVertexCount);

	Entity targetMarker = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, 0.0f, 0.0f),
			float3(0.0f, 0.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		LookOnMarkerTag(),
		Name("TargetMarker"),
		FollowPosition(float3(), kInvalidEntity),
		PosePosState(POSE_POS_FOLLOW),
		UIComponent("LookOnMaker", float2(0.0f, 0.0f), float2(0.6f, 0.6f), 0.0f),
		SpriteComponent(float3(0.0f, 2.5f, 0.0f), float3(), true),
		RailFly(0.08f, 0.09f)
	);

	Entity spawner = newChunk.CreateNewEntity(
		TutorialSpawner(
			{
				{true, "StartText", false, ""},
				{true, "TutorialAttack", true, "Tutorial1Phase1"},
				{true, "TutorialClear1", false, ""},
				{true, "TutorialAttack2", false, ""},
				{true, "TutorialAttack3", true, "Tutorial1Phase2"},
				{true, "TutorialCursor1", true, "Tutorial1Phase3"},
				{true, "Phase1", false, "PhaseClear"},
				{true, "Phase2", true, "PhaseClear"},
				{true, "TutorialEnemy", false, ""},
				{true, "TutorialEnemy2", false, ""},
				{true, "TutorialEnemy3", true, "Tutorial1Phase4"},
				{true, "TutorialClear", false}
			}

		)
	);

	Entity hpBack = newChunk.CreateNewEntity(
		UIComponent("UIBack", float2(-0.58f, 0.9f), float2(0.791f, 0.08f), 0.0f)
	);


	Entity hpGauge = newChunk.CreateNewEntity(
		UIComponent("UIGauge", float2(-0.58f, 0.9f), float2(0.791f, 0.08f), 0.0f),
		HPGaugeUI(player, float2(-0.58f, 0.9f), float2(0.791f, 0.08f))

	);



	Entity cameraRig = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, 0.5f, 0.0f) + kDefaultWorldPosition,
			float3(55.0f, 0.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		FollowPosition(float3(0.0f, 0.0f, 0.3f), player, FOLLOW_POS_LOCALOFFSET | FOLLOW_POS_FIXED_Y),
		FollowLeap(float3(kPlayerMoveSpeed.x, 0.0f, kPlayerMoveSpeed.y)),
		PosePosState(POSE_POS_FOLLOW),
		CameraPoint(100, 100.0f, 100.0f, float3(0.0f, 0.0f, -15.0f)),
		CameraChangeEffect("CameraChange")
	);

	Entity camera = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, 0.0f, 0.0f),
			float3(0.0f, 0.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		Camera(100, float3(0.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), 60.0f, 1.77777f, 0.05f, 1000.0f),
		CameraMover(cameraRig),
		CameraTag(),
		PosePosState(POSE_POS_CAMERA),
		PoseRotState(POSE_ROT_CAMERA)
	);



	Entity worldPower = newChunk.CreateNewEntity(
		WorldPower(float3(0.0f, -1.2f / 60.0f, 0.0f), float3(0.5f, 1.0f, 0.5f))
	);


	Entity floor2 = newChunk.CreateNewEntity(
		TRANSFORM_COMPONENT(
			float3(0.0f, -40.0f, 0.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(kDebugWorldSize.x, 80.0f, kDebugWorldSize.z)
		),
		ModelKey("Box"),
		BoxCollider(float3(0.0f, 30.0f, 0.0f), float3(kDebugWorldSize.x, 20.0f, kDebugWorldSize.z)),
		OBBCollider(OBB_PushOutLocked),
		AlphaBlendComponent("Red", "Blue"),
		UseShadowShader()
	);


	Entity floor3 = newChunk.CreateNewEntity(
		TRANSFORM_COMPONENT(
			float3(kDebugWorldSize.x / 2.0f, kDebugWorldSize.y / 2.0f, 0.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(kWallThickness, kDebugWorldSize.y, kDebugWorldSize.z)
		),
		// ModelKey("Box"),
		BoxCollider(float3(0.0f, 0.0f, 0.0f), float3(0.02f, kDebugWorldSize.y, kDebugWorldSize.z)),
		OBBCollider(OBB_PushOutLocked),
		UseGhostShader()
	);

	Entity floor4 = newChunk.CreateNewEntity(
		TRANSFORM_COMPONENT(
			float3(-kDebugWorldSize.x / 2.0f, kDebugWorldSize.y / 2.0f, 0.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(kWallThickness, kDebugWorldSize.y, kDebugWorldSize.z)
		),
		// ModelKey("Box"),
		BoxCollider(float3(0.0f, 0.0f, 0.0f), float3(0.02f, kDebugWorldSize.y, kDebugWorldSize.x)),
		OBBCollider(OBB_PushOutLocked),
		UseGhostShader()
	);


	Entity floor5 = newChunk.CreateNewEntity(
		TRANSFORM_COMPONENT(
			float3(0.0f, kDebugWorldSize.y / 2.0f, kDebugWorldSize.z / 2.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(kDebugWorldSize.x, kDebugWorldSize.y, kWallThickness)
		),
		// ModelKey("Box"),
		BoxCollider(float3(0.0f, 0.0f, 0.0f), float3(kDebugWorldSize.x, kDebugWorldSize.y, 0.02f)),
		OBBCollider(OBB_PushOutLocked),
		UseGhostShader()

	);

	Entity floor6 = newChunk.CreateNewEntity(
		TRANSFORM_COMPONENT(
			float3(0.0f, kDebugWorldSize.y / 2.0f, -kDebugWorldSize.z / 2.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(kDebugWorldSize.x, kDebugWorldSize.y, kWallThickness)
		),
		// ModelKey("Box"),
		BoxCollider(float3(0.0f, 0.0f, 0.0f), float3(kDebugWorldSize.x, kDebugWorldSize.y, 0.02f)),
		OBBCollider(OBB_PushOutLocked),
		UseGhostShader()
	);


	// マップ下の海を生成
	Entity sea = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, -16.0f, 15.0f) + kDefaultWorldPosition,
			float3(90.0f, 0.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		UIComponent("Sea", float2(), float2(kDebugWorldSize.x * 10.0f, kDebugWorldSize.z * 6.0f), 0.0f, 0.15f, float2(), float2(10.0f, 10.0f)),
		SpriteComponent(float3(0.0f, 0.0f, 0.0f), float3(0.0f, 0.0f, 0.0f), false),
		Name("Sea"),
		UVMove(float2(0.0015f, 0.0025f)),
		WaveShader(1.0f, 0.8f, float2(10.0f, 10.0f), 0.01f, float2(kDefaultWorldPosition.x, kDefaultWorldPosition.z))
	);

	Entity underFloor = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, -20.0f, 15.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(kDebugWorldSize.x * 10.0f, 1.0, kDebugWorldSize.z * 6.0f)
		),
		WaveShader(0.0f, 0.8f, float2(10.0f, 10.0f), 0.01f, float2(kDefaultWorldPosition.x, kDefaultWorldPosition.z)),
		ModelKey("Sea"),
		AlphaBlendComponent("White", "Blue")
	);


	//Entity battleStart = newChunk.CreateNewEntity(
	//	CreateEffect(BATTLESTART, float2(0.0f, 0.4f), 0.0f, 120.0f)
	//);

	Entity white = newChunk.CreateNewEntity(
		CreateEffect(WHITEMINIFADE_CLEAR, float2(0.0f, 0.0f), 0.0f, 0.0f)
	);

	Entity snowEffect = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, 5.0f, -5.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		EfkEffectKey(kSnowEffect, true)  // ループ再生
	);

	Entity configUI = newChunk.CreateNewEntity(
		SpawnJson("GameControllerUI", 0.0f, float3())
	);


	Entity light = newChunk.CreateNewEntity(
		Position(float3(0.0f, 0.0f, 0.0f) + kDefaultWorldPosition),
		Light(float3(0.35f, -1.0f, 0.8f), float3(0.1f, 0.1f, 0.1f), true)
	);

	PlaySound(LoadSound("Assets/Sound/gamebgm.mp3", true));

	return newChunk;
}

void TutorialWorld::UpdateChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize)
{
	// Physics系の処理を行う
	WorldPowerSystem(a_chunk, a_context);
	ForceSystem(a_chunk, a_context);
	VelocitySystem(a_chunk, a_context);
	AngularVelocitySystem(a_chunk, a_context);
	PhysicsPoseSystem(a_chunk, a_context);
	ColliderSystem(a_chunk, a_context);
	ColliderCheckSystem(a_chunk, a_context);
	SectorCheckSystem(a_chunk, a_context);
	ColliderBackSystem(a_chunk, a_context);
	LatePhysicsPoseSystem(a_chunk, a_context);

	// 物理挙動の結果に基づいてキャラクターのステートを決定する
	GroundedSystem(a_chunk, a_context);
	CharacterActionMaskSystem(a_chunk, a_context);
	MoveInputResolveSystem(a_chunk, a_context, a_aiManager);

	// Pose系の処理を行う
	InputMoveSystem(a_chunk, a_context);
	InputRotatoSystem(a_chunk, a_context);
	FlipSystem(a_chunk, a_context);
	MoveForwardSystem(a_chunk, a_context);
	LeapSystem(a_chunk, a_context);
	ShakingSystem(a_chunk, a_context);
	TrackingWarpSystem(a_chunk, a_context);
	RailSystem(a_chunk, a_context);
	FlySystem(a_chunk, a_context);
	ShakeSystem(a_chunk, a_context);
	PoseSystem(a_chunk, a_context);

	// 追従などの遅延系処理
	LookMoveSystem(a_chunk, a_context);
	LookSystem(a_chunk, a_context);
	LookOnSystem(a_chunk, a_context);
	FollowTransformSystem(a_chunk, a_context);
	CameraMoveSystem(a_chunk, a_context);
	LatePoseSystem(a_chunk, a_context);
	// Transform適用
	TransformSystem(a_chunk, a_context);

	// Transform等を使用するSystemを実行
	RaySystem(a_chunk, a_context);
	CameraViewSystem(a_chunk, a_context);
	RailUpdateSystem(a_chunk, a_context);

	// AI更新
	a_aiManager.WriteSystem(AISystemInfo());
	AISenseSystem(a_chunk, a_context, a_aiManager);
	a_aiManager.Tick(a_context.deltaTime);

	// キャラクターのシステム
	AttackHitSystem(a_chunk, a_context, a_response, a_aiManager);
	CharacterAttackSystem(a_chunk, a_context);
	PlayerJumpSystem(a_chunk, a_context);
	AttackStartupSystem(a_chunk, a_context);
	AttackActionSystem(a_chunk, a_context);
	AttackWaitActionSystem(a_chunk, a_context);
	JumpPhysicsSystem(a_chunk, a_context);
	GuardSystem(a_chunk, a_context);
	GuardActionSystem(a_chunk, a_context);
	HitPointSystem(a_chunk, a_context);
	AttackHitRecordCleanupSystem(a_chunk, a_context);
	AttackInstanceEndCheckSystem(a_chunk, a_context);
	AttackInstanceResolveSystem(a_chunk, a_context, a_aiManager);
	EntryActionSystem(a_chunk, a_context);
	PlayerDeadSystem(a_chunk, a_context, a_response);
	PlayerHealSystem(a_chunk, a_context);
	EnemyDeadSystem(a_chunk, a_context, a_response);
	BossDeadSystem(a_chunk, a_context, a_response);

	KnockbackStateSystem(a_chunk, a_context);
	LookOnStateSystem(a_chunk, a_context);
	KnockbackSystem(a_chunk, a_context);

	// Effect系統を処理
	CreateTutorialTextSystem(a_chunk, a_context);
	ControllerInputUISystem(a_chunk, a_context);
	UITextBoxCursorSystem(a_chunk, a_context);
	UVMoveSystem(a_chunk, a_context);
	UILerpSystem(a_chunk, a_context);
	StartUISystem(a_chunk, a_context);
	FadeUISystem(a_chunk, a_context);
	ZoomMoveSystem(a_chunk, a_context);
	TrailSystem(a_chunk, a_context);
	SpriteAnimationSystem(a_chunk, a_context);
	HPGaugeSystem(a_chunk, a_context);
	SoundSystem(a_chunk, a_context);
	SpawnEfkEffectAreaSystem(a_chunk, a_context);
	DecalDrawSystem(a_chunk, a_context);
	SpawnEfkEffectSystem(a_chunk, a_context);
	UpdateEfkEffectSystem(a_chunk, a_context);
	UpdateWaveSystem(a_chunk, a_context);

	// ステージ読み込み
	SpawnJsonSystem(a_chunk, a_context, a_response);
	CreateEffectSystem(a_chunk, a_context);

	// 終了処理
	LifeTimeSystem(a_chunk, a_context);
	DeleteOnInputSystem(a_chunk, a_context);
	CheckClearTutorialSystem(a_chunk, a_context, a_response, a_aiManager, a_serialize);
	ResetSystem(a_chunk, a_context);
	ChunkChangeSystem(a_chunk, a_context, a_response);
}

void TutorialWorld::HandleSystemResponse(SystemResponse& a_response)
{
	if (!a_response.IsWorldRequest()) return;

	worldRequest(a_response.GetWorldRequest());
}

void TutorialWorld::SpawnPostProcessing(const std::vector<Entity>& entities, Chunk& a_chunk, SystemContext& a_context, AIManager& a_aiManager, const SpawnRequest& a_request)
{
	for (auto it : entities)
	{
		// トレイルを登録
		RegisterTrail(a_chunk, a_context, it);

		ComponentHandle<LeapPosComponent> leap = a_chunk.GetComponent<LeapPosComponent>(it);
		if (leap.IsValid())
		{
			leap->leapStartPos += a_request.offset;
			leap->leapEndPos += a_request.offset;
		}

		ComponentHandle<MotionTransform> motion = a_chunk.GetComponent<MotionTransform>(it);
		ComponentHandle<PosePosState> posState = a_chunk.GetComponent<PosePosState>(it);
		if (!motion.IsValid() || posState.IsValid()) continue;
		motion->motionPos += a_request.offset;

		ComponentHandle<EnemyTag> enemyTag = a_chunk.GetComponent<EnemyTag>(it);
		if (!enemyTag.IsValid()) continue;


		ComponentHandle<AttackKeyLoad> keyLoad = a_chunk.GetComponent<AttackKeyLoad>(it);
		if (keyLoad.IsValid())
		{
			std::ifstream stream(kAttackDataPath);
			if (!stream.is_open()) continue;
			nlohmann::json json;
			stream >> json;
			AttackStatus status;
			for (auto attackIt : keyLoad.Look().attackKeys)
			{
				status.attackPowers.push_back(
					AttackPower(
						json[attackIt].value("MinLength", 0.0f),
						json[attackIt].value("MaxLength", 0.0f),
						json[attackIt].value("Angle", 0.0f),
						json[attackIt].value("MaxHeight", 0.0f),
						json[attackIt].value("MaxLowness", 0.0f),
						json[attackIt].value("DamageValue", 0.0f),
						json[attackIt].value("MotionTime", 0.0f),
						json[attackIt].value("LifeTime", 0.0f),
						float3(
							json[attackIt].value("FollowOffsetX", 0.0f),
							json[attackIt].value("FollowOffsetY", 0.0f),
							json[attackIt].value("FollowOffsetZ", 0.0f)
						),
						json[attackIt].value("WaitTime", 0.0f),
						json[attackIt].value("StartupTime", 0.0f),
						attackIt,
						json[attackIt].value("EndWithOwnerAction", true))

				);

			}

			a_chunk.AddComponent(it, status);
			a_chunk.DeleteChunkComponent(it, AttackKeyLoad::kTypeId);
			// AIを登録
			RegisterEnemyAI(a_chunk, a_aiManager, it);

		}
	}
}
