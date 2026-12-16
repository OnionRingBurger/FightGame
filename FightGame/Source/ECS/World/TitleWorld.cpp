#include "TitleWorld.h"
#include "Components.h"
#include "System.h"
#include "Sound.h"
#include "GameData.h"
#include "Defines.h"
#include "GameSystemResponse.h"

using namespace Component;

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="a_modelCache">モデルのキャッシュ</param>
/// <param name="a_uiCache">UIのキャッシュ</param>
/// <param name="a_effectCache">エフェクトのキャッシュ</param>
/// <param name="a_tutorialRequest">チュートリアル要求関数</param>
/// <param name="a_worldRequest">World変更要求関数</param>
/// <param name="a_stageRequest">ステージ変更リクエスト</param>
/// <param name="a_input">入力</param>
/// <param name="a_serialize">コンポーネント変換機</param>
/// <param name="a_prefabManager">プレファブ管理機能</param>
TitleWorld::TitleWorld(IModelCacheAcquisition& a_modelCache, IUICacheAcquisition& a_uiCache, IEffectCacheAcquisition& a_effectCache, std::function<void(int)> a_tutorialRequest, std::function<void(std::string)> a_worldRequest, std::function<void(int)> a_stageRequest, Input& a_input, ComponentsSerialize& a_serialize, PrefabManager& a_prefabManager)
	: World(a_modelCache,
		a_uiCache,
		a_effectCache,
		a_tutorialRequest,
		a_input,
		a_serialize,
		a_prefabManager)
	, worldRequest(a_worldRequest)
	, stageRequest(a_stageRequest)
{

	// キー入力を登録
	a_input.RegisterButton("Select", XINPUT_GAMEPAD_A);
	a_input.RegisterKey("Select", VK_SPACE);

}


/// <summary>
/// チャンク生成
/// </summary>
/// <param name="a_aiManager">AI管理機能</param>
/// <returns>生成したチャンク</returns>
Chunk TitleWorld::CreateNewChunk(AIManager& a_aiManager)
{
	(void)a_aiManager;
	Chunk newChunk;

	ResetSound();

	srand(time(nullptr));

	Entity titleLogo = newChunk.CreateNewEntity(
		UIComponent("TitleLogo", float2(0.0f, 0.4f), float2(1.7f, 0.7f), 0.0f),
		UIShake(float2(0.0f, 0.4f), float2(0.0005f, 0.0005f), float2(0.5f, 0.5f), 15.0f, 180.0f, 10.0f)
	);

	Entity titleCameraPoint = newChunk.CreateNewEntity(
		Name("CameraPoint"),
		MOVE_AND_TRANSFORM_COMPONENT(float3(-3.0f, -8.0f, -13.0f), float3(0.0f, 20.0f, 0.0f), float3(1.0f, 1.0f, 1.0f)),
		PosePosState(POSE_POS_LEAP),
		CameraPoint(100, 100.0f, 100.0f),
		RailFly(0.4f, 0.02f)
	);

	Entity titleCamera = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(float3(0.0f, 0.0f, 0.0f), float3(0.0f, 0.0f, 0.0f), float3(1.0f, 1.0f, 1.0f)),
		PosePosState(POSE_POS_CAMERA),
		PoseRotState(POSE_ROT_CAMERA),
		Camera(10, float3{ 0.0f, 0.0f, 1.0f }, float3{ 0.0f, 1.0f, 0.0f }, 60.0f, 1.777777, 0.05f, 1000.0f),
		CameraMover(titleCameraPoint),
		CameraTag()
	);


	Entity character = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(-2.0f, 65.5f, -6.0f),
			float3(0.0f, 0.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		ModelKey("Box"),
		GroundedState(),
		DeadState(),
		ActionMask(),
		Velocity(),
		BoxCollider(float3(0.0f, 0.0f, 0.0f), float3(1.0f, 1.0f, 1.0f)),
		OBBCollider(),
		HitInfomation(),
		AlphaBlendComponent("Red", "Red"),
		EntryAction(0.1f),
		Force(float3(0.0f, -1.2f / 60.0f, 0.0f))
	);

	Entity enemy1 = newChunk.CreateNewEntity(
		Name("Character"),
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(6.0f, -9.5f, -0.5f),
			float3(0.0f, 42.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		ModelKey("Box"),
		AlphaBlendComponent("Red", "Purple"),
		ShakeComponent(float3(0.05f, 0.05f, 0.05f), float3(1.1f, 1.1f, 1.1f), FLT_MAX, 1.0f)
	);

	Entity enemy2 = newChunk.CreateNewEntity(
		Name("Character"),
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(-4.0f, -9.5f, 2.5f),
			float3(0.0f, 42.0f, 0.0f),
			float3(1.0f, 1.0f, 1.0f)
		),
		ModelKey("Box"),
		InputMove(kPlayerMoveSpeed),
		MoveInputResult(),
		PlayerTag(),
		Firework(FIREWORK_NONE),
		GroundedState(),
		DeadState(),
		ActionMask(),
		Force(),
		BoxCollider(float3(0.0f, 0.0f, 0.0f), float3(1.0f, 1.0f, 1.0f)),
		OBBCollider(),
		HitInfomation(),
		JumpPower(float3(0.0f, 20.0f / 60.0f, 0.0f)),
		AttackKeyLoad({ "Player1Attack1", "Player1Attack2" }),
		PoseRotState(POSE_ROT_LOOKMOVE),
		HitPoint(15.0f),
		AttackHitRecord(),
		GuardState(0.2f, 3.0f),
		Name("Player"),
		InterferenceResult(),
		GhostAreaComponent(1.4f),
		AlphaBlendComponent("Blue", "Green"),
		AngularVelocity(float3(0.0f, 12.0f, 0.0f))
	);

	Entity floor = newChunk.CreateNewEntity(
		TRANSFORM_COMPONENT(
			float3(0.0f, -50.0f, 0.0f),
			float3(0.0f, 0.0f, 0.0f),
			float3(kDebugWorldSize.x, 80.0f, kDebugWorldSize.z)
		),
		BoxCollider(float3(0.0f, 30.0f, 0.0f), float3(kDebugWorldSize.x, 20.0f, kDebugWorldSize.z)),
		OBBCollider(OBB_PushOutLocked),
		ModelKey("Floor"),
		AlphaBlendComponent("Red", "Blue"),
		UseShadowShader()
	);


	Entity underSea = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, -40.0f, 10.0f),
			float3(0.0f, 0.0f, 0.0f),
			float3(kDebugWorldSize.x * 10.0f, 1.0, kDebugWorldSize.z * 6.0f)
		),
		ModelKey("Floor"),
		AlphaBlendComponent("White", "White")
	);
	
	// 空
	Entity sky = newChunk.CreateNewEntity(
		MOVE_AND_TRANSFORM_COMPONENT(
			float3(0.0f, 0.0f, 80.0f),
			float3(0.0f, 0.0f, 0.0f),
			float3(kDebugWorldSize.x * 10.0f, 180.0, 1.0f)
		),
		ModelKey("Floor"),
		AlphaBlendComponent("Sky", "Blue")
	);

	//// 演出用重力
	//Entity worldPower = newChunk.CreateNewEntity(
	//	WorldPower(float3(0.0f, -1.2f / 60.0f, 0.0f), float3(0.5f, 1.0f, 0.5f))
	//);

	// タイトルロゴ
	Entity title = newChunk.CreateNewEntity(
		SpawnJson("TitleCursor", 0.0f, float3())
	);

	// 開始時フェードアウト
	Entity fade = newChunk.CreateNewEntity(
		CreateEffect(WHITEFADE_CLEAR)
	);

	// ライト作成
	Entity light = newChunk.CreateNewEntity(
		Position(float3(0.0f, -10.0f, 0.0f)),
		Light(float3(-0.5f, -1.0f, 1.8f), float3(0.1f, 0.1f, 0.1f), true)
	);

	// BGM再生
	PlaySound(LoadSound("Assets/Sound/title.mp3", true));


	for (int i = 0; i < 30; i++)
	{
		float3 rot(
			(float)(std::rand() % 180 - 90),
			(float)(std::rand() % 360),
			0.0f
		);

		Entity fire = newChunk.CreateNewEntity(
			MOVE_AND_TRANSFORM_COMPONENT(
				float3(5.0f, -8.5f, 0.0f),
				rot,
				float3(0.024f, 0.024f, 0.24f)
			),
			ModelKey("Floor"),
			MoveForward(0.039f, 0.993f),
			Force(float3(0.0f, -0.000025f, 0.0f), 1.0f),
			AlphaBlendComponent("Blue", "Alpha"),
			LifeTime(370.0f)
		);
	}

	for (int i = 0; i < 30; i++)
	{
		float3 rot(
			(float)(std::rand() % 180 - 90),
			(float)(std::rand() % 360),
			0.0f
		);

		Entity fire = newChunk.CreateNewEntity(
			MOVE_AND_TRANSFORM_COMPONENT(
				float3(-3.0f, -7.5f, 0.0f),
				rot,
				float3(0.024f, 0.024f, 0.24f)
			),
			ModelKey("Floor"),
			MoveForward(0.052f, 0.993f),
			Force(float3(0.0f, -0.000025f, 0.0f), 1.0f),
			AlphaBlendComponent("Red", "Alpha"),
			LifeTime(280.0f)
		);
	}

	Entity titleSpawner = newChunk.CreateNewEntity(
		Position(0.0f, -8.0f, 0.0f),
		TitleSpawner(float3(5.0f, 1.0f, 3.0f), 30, 300.0f)
	);

	Entity titleSpawner2 = newChunk.CreateNewEntity(
		Position(0.0f, -8.0f, 0.0f),
		TitleSpawner(float3(5.0f, 1.0f, 3.0f), 30, 225.0f)
	);

	PlaySound(LoadSound("Assets/Sound/titleeffect.mp3"));


	return newChunk;
}

void TitleWorld::InitChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize)
{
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

	
	SpawnJsonSystem(a_chunk, a_context, a_response);

	EnemyAttackLoadSystem(a_chunk, a_context);

	// リザルトなどをリセット
	ResetSystem(a_chunk, a_context);
}



void TitleWorld::UpdateChunk(Chunk& a_chunk, SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize)
{

	SpawnJsonSystem(a_chunk, a_context, a_response);
	UnlockStageEntitySystem(a_chunk, a_context);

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

	UILerpSystem(a_chunk, a_context);
	UVMoveSystem(a_chunk, a_context);
	UIShakeSystem(a_chunk, a_context);
	TitleSpawnSystem(a_chunk, a_context);

	CursorSelectSystem(a_chunk, a_context, a_response, a_aiManager, a_serialize);
	SoundSystem(a_chunk, a_context);

	CameraViewSystem(a_chunk, a_context);
	FadeUISystem(a_chunk, a_context);
	CreateEffectSystem(a_chunk, a_context);

	// 終了処理
	LifeTimeSystem(a_chunk, a_context);
	ResetSystem(a_chunk, a_context);
	ChunkChangeSystem(a_chunk, a_context, a_response);
}

void TitleWorld::InitResponse(std::unique_ptr<SystemResponse>& response)
{
	response = std::make_unique<GameSystemResponse>();
}

void TitleWorld::HandleSystemResponse(SystemResponse& a_response)
{;

	GameSystemResponse& response = dynamic_cast<GameSystemResponse&>(a_response);

	if (response.IsStageRequest())
	{
		stageRequest(response.GetStageIndex());
	}

	if (!response.IsWorldRequest()) return;

	worldRequest(response.GetWorldRequest());
}


