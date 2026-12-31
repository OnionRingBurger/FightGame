#include "ProtoWorld.h"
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
#include "GameSystemResponse.h"

#include <fstream>
#include <vector>

ProtoWorld::ProtoWorld(IModelCacheAcquisition& a_modelCache, IUICacheAcquisition& a_uiCache, IEffectCacheAcquisition& a_effectCache, IAnimationCacheAcquisition& a_animationCache, std::function<void(int)> a_tutorialRequest, std::function<void(std::string)> a_worldRequest, std::function<void(int)> a_stageRequest, Input& a_input, ComponentsSerialize& a_serialize, PrefabManager& a_prefabManager, int a_stage)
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
	, stageRequest(a_stageRequest)
	, stage(a_stage)
{
	AddGameBind(a_input);
}

// AIの初期化
// BTを作成する
void ProtoWorld::InitAI(AIManager& a_aiManager)
{
	std::unique_ptr<BehaviorTree> bt = std::make_unique<BehaviorTree>();
	RootNode& root = bt->GetRoot();

	std::unique_ptr<ReactiveSelector> fightSelector = std::make_unique<ReactiveSelector>();

	fightSelector->AddNode(std::make_unique<InAttackRangeDecorator>(std::make_unique<UseAttackAction>()));
	fightSelector->AddNode(std::make_unique<ChasePlayerAction>(1.0f));

	std::unique_ptr<ReactiveSelector> neutralSelector = std::make_unique<ReactiveSelector>();
	neutralSelector->AddNode(std::make_unique<InAttackRangeDecorator>(std::make_unique<UseAttackAction>()));
	neutralSelector->AddNode(std::make_unique<ChasePlayerAction>(0.95f));
	

	std::unique_ptr<ReactiveSelector> guardSelector = std::make_unique<ReactiveSelector>();
	guardSelector->AddNode(std::make_unique<UseBestDamageAttackAction>());
	guardSelector->AddNode(std::make_unique<GuardNode>());


	std::unique_ptr<StanceNode> stance = std::make_unique<StanceNode>(
		std::move(guardSelector),
		std::move(fightSelector),
		std::move(neutralSelector)
	);

	root.AddNode(std::move(stance));

	a_aiManager.RegisterTree("Enemy", std::move(bt));
}

// 初期生成
// プレイヤー、マップ、スポナーを生成する
Chunk ProtoWorld::CreateNewChunk(AIManager& a_aiManager)
{
	
	Chunk newChunk;

	// プレイヤー作成
	Entity player = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, 55.5f, -5.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		ModelKey("Player", float3(0.0f, 0.0f, 0.0f), float3(0.0f, 0.0f, 0.0f)),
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
		GuardState(0.2f, 1.8f),
		Name("Player"),
		InterferenceResult(),
		GhostAreaComponent(1.4f),
		LookOnState(7.0f, 7.8f),
		AlphaBlendComponent("Red", "Red"),
		EntryAction(120.0f),
		GameOverTarget(),
		TrailComponent(TrailEffect::LINE_NONE, 0.92f, 0.5f, float3(0.0f, 0.0f, 0.0f), 0.0f, TrailTextureType::PlayerTrail)
	);

	//Entity turret = newChunk.CreateNewEntity(
	//	MOVE_AND_TRANSFORM_COMPONENT(
	//		float3(0.0f, 0.0f, 0.0f),
	//		float3(0.0f, 0.0f, 0.0f),
	//		float3(1.0f, 1.0f, 1.0f)
	//	),
	//	FollowPosition(float3(0.0f, 0.6f, 0.0f), player, FOLLOW_POS_LOCALOFFSET),
	//	FollowRotation(float3(), player),
	//	PosePosState(POSE_POS_FOLLOW),
	//	PoseRotState(POSE_ROT_FOLLOW),
	//	ModelKey("PlayerTurret")
	//);

	// 敵用のマーカー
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


	// ステージ情報
	StageData data;
	// ステージ内のフェーズ情報
	std::vector<std::string> phaseKeys;

	// ステージ毎の色
	AlphaBlendComponent floorColor;
	AlphaBlendComponent seaColor;

	// ステージ情報からコンポーネントを作成
	StageToComponent(phaseKeys, data, floorColor, seaColor);

	StageToEntity(newChunk);


	// ステージ情報を登録
	Entity stageData = newChunk.CreateNewEntity(
		Name("StageData"),
		data
	);
	// フェーズ情報をスポナーに登録
	Entity spawner = newChunk.CreateNewEntity(
		PhaseSpawner(phaseKeys)
	);

	// HPゲージ
	Entity hpBack = newChunk.CreateNewEntity(
		UIComponent("UIBack", float2(-0.58f, 0.9f), float2(0.791f, 0.08f), 0.0f, 1.0f, float2(1.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityUIDrawLow)
	);
	Entity hpGauge = newChunk.CreateNewEntity(
		UIComponent("UIGauge", float2(-0.58f, 0.9f), float2(0.791f, 0.08f), 0.0f, 1.0f, float2(1.0f, 0.0f), float2(1.0f, 1.0f), true, PriorityUIDraw),
		HPGaugeUI(player, float2(-0.58f, 0.9f), float2(0.791f, 0.08f))
	);



#ifdef CAMERA_3RD
	Entity cameraRig = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, 0.5f, 0.0f) + kDefaultWorldPosition,
			float3(30.0f, 0.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		CameraRigTag(),
		FollowPosition(float3(0.0f, 0.0f, 0.0f), player, FOLLOW_POS_LOCALOFFSET | FOLLOW_POS_FIXED_Y),
		FollowLeap(float3(kPlayerMoveSpeed.x, 0.0f, kPlayerMoveSpeed.y)),
		PosePosState(POSE_POS_FOLLOW),
		CameraPoint(100.0f, 100.0f, 100.0f, float3(0.0f, 0.0f, -10.5f))
	);

	Entity camera = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, 0.0f, 0.0f),
			float3(0.0f, 0.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		Camera(100.0f, float3(0.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), 60.0f, 1.77777f, 0.05f, 1000.0f),
		CameraTag(),
		PosePosState(POSE_POS_CAMERA),
		PoseRotState(POSE_ROT_CAMERA)
	);

#else

	// カメラ作成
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

#endif

	// 重力
	Entity worldPower = newChunk.CreateNewEntity(
		WorldPower(float3(0.0f, -1.2f / 60.0f, 0.0f), float3(0.5f, 1.0f, 0.5f))
	);

	// 床を作成
	Entity floor = newChunk.CreateNewEntity(
		TRANSFORM_COMPONENT(
			float3(0.0f, -40.0f, 0.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(kDebugWorldSize.x, 80.0f, kDebugWorldSize.z)
		),
		ModelKey("Floor"),
		BoxCollider(float3(0.0f, 30.0f, 0.0f), float3(kDebugWorldSize.x, 20.0f, kDebugWorldSize.z)),
		OBBCollider(OBB_PushOutLocked),
		floorColor,
		UseShadowShader()
	);

	// 飾り用の壁面を作成
	Entity floor2 = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(16.0f, -40.0f, kDebugWorldSize.z / 2.0f + 12.0f) + kDefaultWorldPosition,
			float3(-0.8f, 0.0f, 7.0f),
			float3(9.8f, 82.0f, 6.0f)
		),
		ModelKey("Floor"),
		floorColor,
		UseShadowShader(),
		RailFly(1.0f, 0.01f)
	);

	Entity floor3 = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(-22.0f, -40.0f, kDebugWorldSize.z / 2.0f + 8.0f) + kDefaultWorldPosition,
			float3(-0.5f, 0.0f, -9.0f),
			float3(15.8f, 85.0f, 5.2f)
		),
		ModelKey("Floor"),
		RailFly(1.0f, 0.011f),
		floorColor,
		UseShadowShader()
	);


	Entity floor4 = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(kDebugWorldSize.x / 2.0f + 12.0f, -40.0f, 15.0f) + kDefaultWorldPosition,
			float3(-12.0f, 0.0f, -1.0f),
			float3(3.2f, 85.0f, 11.8f)
		),
		ModelKey("Floor"),
		floorColor,
		RailFly(1.0f, 0.009f),
		UseShadowShader()
	);

	Entity floor5 = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(-kDebugWorldSize.x / 2.0f - 11.0f, -40.0f, 12.0f) + kDefaultWorldPosition,
			float3(-12.0f, 3.0f, -1.0f),
			float3(5.2f, 82.0f, 11.8f)
		),
		RailFly(1.0f, 0.01f),
		ModelKey("Floor"),
		floorColor,
		UseShadowShader()
	);

	Entity floor6 = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(-kDebugWorldSize.x / 2.0f - 9.5f, -40.0f, -9.5f) + kDefaultWorldPosition,
			float3(7.0f, 3.0f, -2.0f),
			float3(1.2f, 69.0f, 2.2f)
		),
		RailFly(1.0f, 0.014f),
		ModelKey("Floor"),
		floorColor,
		UseShadowShader()
	);


	// 壁面を生成
	Entity wall = newChunk.CreateNewEntity(
		TRANSFORM_COMPONENT(
			float3(kDebugWorldSize.x / 2.0f, kDebugWorldSize.y / 2.0f, 0.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(kWallThickness, kDebugWorldSize.y, kDebugWorldSize.z)
		),
		BoxCollider(float3(0.0f, 0.0f, 0.0f), float3(0.02f, kDebugWorldSize.y, kDebugWorldSize.z)),
		OBBCollider(OBB_PushOutLocked),
		UseGhostShader()
	);

	Entity wall1 = newChunk.CreateNewEntity(
		TRANSFORM_COMPONENT(
			float3(-kDebugWorldSize.x / 2.0f, kDebugWorldSize.y / 2.0f, 0.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(kWallThickness, kDebugWorldSize.y, kDebugWorldSize.z)
		),
		BoxCollider(float3(0.0f, 0.0f, 0.0f), float3(0.02f, kDebugWorldSize.y, kDebugWorldSize.x)),
		OBBCollider(OBB_PushOutLocked),
		UseGhostShader()
	);

	Entity wall2 = newChunk.CreateNewEntity(
		TRANSFORM_COMPONENT(
			float3(0.0f, kDebugWorldSize.y / 2.0f, kDebugWorldSize.z / 2.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(kDebugWorldSize.x, kDebugWorldSize.y, kWallThickness)
		),
		BoxCollider(float3(0.0f, 0.0f, 0.0f), float3(kDebugWorldSize.x, kDebugWorldSize.y, 0.02f)),
		OBBCollider(OBB_PushOutLocked),
		UseGhostShader()

	);

	Entity wall3 = newChunk.CreateNewEntity(
		TRANSFORM_COMPONENT(
			float3(0.0f, kDebugWorldSize.y / 2.0f, -kDebugWorldSize.z / 2.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(kDebugWorldSize.x, kDebugWorldSize.y, kWallThickness)
		),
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
		seaColor
	);

	// ライト作成
	Entity light = newChunk.CreateNewEntity(
		Position(float3(0.0f, 0.0f, 0.0f) + kDefaultWorldPosition),
		Light(float3(0.35f, -1.0f, 0.8f), float3(0.1f, 0.1f, 0.1f), true)
	);

	// 雪エフェクト
	Entity snowEffect = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, 5.0f, -5.0f) + kDefaultWorldPosition,
			float3(0.0f, 0.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		EfkEffectKey(kSnowEffect, true)
	);

	Entity battleStart = newChunk.CreateNewEntity(
		CreateEffect(BATTLESTART, float2(0.0f, 0.4f), 0.0f, 120.0f)		
	);

	Entity white = newChunk.CreateNewEntity(
		CreateEffect(WHITEWAVEEND, float2(0.0f, 0.0f), 0.0f, 0.0f)
	);

	Entity configUI = newChunk.CreateNewEntity(
		SpawnJson("GameControllerUI", 0.0f, float3())
	);

	return newChunk;

}

void ProtoWorld::StageToComponent(std::vector<std::string>& phaseKeys, Component::StageData& data, Component::AlphaBlendComponent& floorColor, Component::AlphaBlendComponent& seaColor)
{
	switch (stage)
	{
	case 2:
		phaseKeys =
		{
			"Stage2Phase1",
			"Stage2Phase2",
			"Stage2Phase3",
			"PhaseClear",
			"Stage2Boss1"
		};

		data = StageData(stage, false, 0);

		PlaySound(LoadSound("Assets/Sound/gamebgm2.mp3", true));
		floorColor = AlphaBlendComponent("Red", "Blue");
		seaColor = AlphaBlendComponent("Purple", "WaveFadeMask_A");

		break;
	default:
		phaseKeys =
		{
			"Stage1Phase1",
			"Stage1Phase2",
			"PhaseClear",
			"Stage1Phase3",
			"Stage1Phase4",
			"PhaseClear",
			"Stage1Boss1"
		};

		PlaySound(LoadSound("Assets/Sound/gamebgm.mp3", true));
		floorColor = AlphaBlendComponent("Red", "Blue");
		seaColor = AlphaBlendComponent("White", "Blue");
		data = StageData(stage, true, 2);

		break;
	}
}

void ProtoWorld::StageToEntity(Chunk& a_chunk)
{
	switch (stage)
	{
	case 2:

		Entity ThunderSpawner = a_chunk.CreateNewEntity(
			EffectSpawnerComponent(
				EffectType::THUNDER_FADE,
				800.0f,
				200.0f
			)
		);

		Entity ThunderSpawner2 = a_chunk.CreateNewEntity(
			EffectSpawnerComponent(
				EffectType::THUNDER_FADE,
				380.0f,
				120.0f
			)
		);

		break;
	}
}

void ProtoWorld::InitChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize)
{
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

	ResetSystem(a_chunk, a_context);
}

void ProtoWorld::UpdateChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize)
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
	EnemyDeadSystem(a_chunk, a_context, a_response);
	BossDeadSystem(a_chunk, a_context, a_response);

	KnockbackStateSystem(a_chunk, a_context);
	LookOnStateSystem(a_chunk, a_context);
	KnockbackSystem(a_chunk, a_context);

	CursorSelectSystem(a_chunk, a_context, a_response, a_aiManager, a_serialize);

	// Effect系統を処理
	ControllerInputUISystem(a_chunk, a_context);
	UVMoveSystem(a_chunk, a_context);
	UILerpSystem(a_chunk, a_context);
	StartUISystem(a_chunk, a_context);
	FadeUISystem(a_chunk, a_context);
	ZoomMoveSystem(a_chunk, a_context);
	TrailSystem(a_chunk, a_context);
	SpriteAnimationSystem(a_chunk, a_context);
	HPGaugeSystem(a_chunk, a_context);
	UIShakeSystem(a_chunk, a_context);
	SoundSystem(a_chunk, a_context);
	SpawnEfkEffectAreaSystem(a_chunk, a_context);
	SpawnEfkEffectSystem(a_chunk, a_context);
	DecalDrawSystem(a_chunk, a_context);
	UpdateEfkEffectSystem(a_chunk, a_context);
	ModelRotatoVelocitySystem(a_chunk, a_context);
	UpdateWaveSystem(a_chunk, a_context);

	// ステージ読み込み
	SpawnJsonSystem(a_chunk, a_context, a_response);
	PlayerHealSystem(a_chunk, a_context);
	EffectSpawnerSystem(a_chunk, a_context);
	CreateEffectSystem(a_chunk, a_context);

	// 終了処理
	LifeTimeSystem(a_chunk, a_context);
	CheckAliveTargetGameOverSystem(a_chunk, a_context, a_response, a_aiManager, a_serialize);
	CheckAliveTargetEnemySystem(a_chunk, a_context, a_response, a_aiManager, a_serialize);
	ResetSystem(a_chunk, a_context);
	ChunkChangeSystem(a_chunk, a_context, a_response);
}

void ProtoWorld::InitResponse(std::unique_ptr<SystemResponse>& response)
{
	response = std::make_unique<GameSystemResponse>();
}

void ProtoWorld::HandleSystemResponse(SystemResponse& a_response)
{
	GameSystemResponse& response = dynamic_cast<GameSystemResponse&>(a_response);

	if (response.IsStageRequest())
	{
		stageRequest(response.GetStageIndex());
	}

	if (!response.IsWorldRequest()) return;

	worldRequest(response.GetWorldRequest());
}

void ProtoWorld::SpawnPostProcessing(const std::vector<Entity>& entities, Chunk& a_chunk, SystemContext& a_context, AIManager& a_aiManager, const SpawnRequest& a_request)
{
	for (auto it : entities)
	{
		// !!!New!!!
		RegisterTrail(a_chunk, a_context, it);

		// Leapの座標も補正する
		ComponentHandle<LeapPosComponent> leap = a_chunk.GetComponent<LeapPosComponent>(it);
		if (leap.IsValid())
		{
			leap->leapStartPos += a_request.offset;
			leap->leapEndPos += a_request.offset;
		}

		// 座標を補正する
		ComponentHandle<MotionTransform> motion = a_chunk.GetComponent<MotionTransform>(it);
		ComponentHandle<PosePosState> posState = a_chunk.GetComponent<PosePosState>(it);
		if (!motion.IsValid() || posState.IsValid()) continue;
		motion->motionPos += a_request.offset;

		// 敵タグがない場合抜ける
		ComponentHandle<EnemyTag> enemyTag = a_chunk.GetComponent<EnemyTag>(it);
		if (!enemyTag.IsValid()) continue;

		// 攻撃を読み込み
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

			// コンポーネントを登録
			a_chunk.AddComponent(it, status);
			a_chunk.DeleteChunkComponent(it, AttackKeyLoad::kTypeId);
			// AIを登録
			RegisterEnemyAI(a_chunk, a_aiManager, it);

		}
	}
}


