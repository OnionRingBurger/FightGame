#include "GameScene.h"

#include "TitleWorld.h"
#include "GameWorld.h"
#include "ClearWorld.h"
#include "ResultWorld.h"
#include "TestWorld.h"
#include "ProtoWorld.h"
#include "TutorialWorld.h"
#include "StartupWorld.h"

constexpr const char* kStartWorld = "Startup";

GameScene::GameScene(
	IModelCacheAcquisition& a_modelCache,
	IUICacheAcquisition& a_uiCache,
	IEffectCacheAcquisition& a_effectCache,
	IAnimationCacheAcquisition& a_animationCache,
	std::function<void(std::string)> a_sceneChangeRequest,
	std::function<void()> a_gameEnd,
	std::function<void()> a_resetFPSRequest,
	std::function<void(bool)> a_setFixedCursor,
	Input& a_input,
	ComponentsSerialize& a_serialize,
	PrefabManager& a_prefabManager)
	: state(GAMESCENE_DEFAULT)
	, isMouseLock(true)
	, sceneChangeRequest(a_sceneChangeRequest)
	, modelCache(a_modelCache)
	, uiCache(a_uiCache)
	, effectCache(a_effectCache)
	, animationCache(a_animationCache)
	, input(a_input)
	, gameEnd(a_gameEnd)
	, resetFPSRequest(a_resetFPSRequest)
	, setFixedCursor(a_setFixedCursor)
	, serialize(a_serialize)
	, prefabManager(a_prefabManager)
	, currentStage(1)
{

	SetWorld(kStartWorld);

	input.RegisterKey("GameEnd", VK_ESCAPE);
	input.RegisterButton("GameEnd", XINPUT_GAMEPAD_START);
	input.RegisterKey("IMGUI", VK_F2);
	input.RegisterKey("ToDebugScene", VK_F3);
	setFixedCursor(isMouseLock);
}

void GameScene::AdvanceUpdate(float dt)
{
	world->ContextUpdate(dt);
}

void GameScene::Update()
{
	world->UpdateWorld();
	if (input.IsRegisterTrigger("GameEnd"))
	{
		gameEnd();
	}
}

void GameScene::Draw()
{
	world->DrawWorld();
}

void GameScene::PostFrameProcess()
{
	ChangeState();
	ChangeWorld();
	ChangeScene();
}

void GameScene::ChangeState()
{

	switch (state)
	{
	case GAMESCENE_DEFAULT:
		if (!tutorialRequests.empty())
		{
			tutorialRequests.pop();
			world->ChangeState(WAIT);
			state = GAMESCENE_TUTORIAL;
			DebugConsole::ToggleConsole();
			std::cout << "チュートリアル起動！" << std::endl;
		}
		else if(input.IsRegisterTrigger("IMGUI"))
		{
#ifdef _DEBUG
			setFixedCursor(false);
			state = GAMESCENE_IMGUI;
			world->ChangeState(IMGUI);

#endif // _DEBUG
		}


		break;
	case GAMESCENE_IMGUI:
		if (input.IsRegisterTrigger("IMGUI"))
		{
			setFixedCursor(true);
			state = GAMESCENE_DEFAULT;
			world->ChangeState(USECHUNK);
		}
		break;

	case GAMESCENE_TUTORIAL:
		if (input.IsRegisterTrigger("TutorialSkip"))
		{
			state = GAMESCENE_DEFAULT;
			world->ChangeState(USECHUNK);
			DebugConsole::ToggleConsole();
		}
		break;

	case GAMESCENE_END:
		sceneChangeRequest("End");
		break;
	}	
}

void GameScene::ChangeWorld()
{
	while (!worldChangeRequests.empty())
	{
		std::string request = worldChangeRequests.front();
		worldChangeRequests.pop();
		// Worldを設定出来たら抜ける
		if (SetWorld(request))
		{
			// Queueは初期化する
			std::queue<std::string> empty;
			worldChangeRequests.swap(empty);
			state = GAMESCENE_DEFAULT;
			std::srand((unsigned)time(NULL));
			resetFPSRequest();
			break;
		}
	}

}

void GameScene::ChangeScene()
{

#ifdef _DEBUG
	if (input.IsRegisterTrigger("ToDebugScene"))
	{
		sceneChangeRequest("CreateGame");
		setFixedCursor(false);
	}
#endif // _DEBUG

}

bool GameScene::SetWorld(std::string a_key)
{
	bool ret = true;
	if (a_key == "Title")
	{
		world = std::make_unique<TitleWorld>(
			modelCache,
			uiCache,
			effectCache,
			animationCache,
			[this](int a_id) {TutorialRequest(a_id); },
			[this](std::string a_key) {WorldRequest(a_key); },
			[this](int a_stage) {StageRequest(a_stage); },
			input,
			serialize,
			prefabManager
		);

		world->InitWorld();
	}
	else if (a_key == "Game")
	{
		world = std::make_unique<GameWorld>(
			modelCache,
			uiCache,
			effectCache,
			animationCache,
			[this](int a_id) {TutorialRequest(a_id); },
			[this](std::string a_key) {WorldRequest(a_key); },
			input,
			serialize,
			prefabManager
		);

		world->InitWorld();

	}
	else if (a_key == "Result")
	{
		world = std::make_unique<ResultWorld>(
			modelCache,
			uiCache,
			effectCache,
			animationCache,
			[this](int a_id) {TutorialRequest(a_id); },
			[this](std::string a_key) {WorldRequest(a_key);},
			input,
			serialize,
			prefabManager
		);

		world->InitWorld();
	}
	else if (a_key == "Clear")
	{
		world = std::make_unique<ClearWorld>(
			modelCache,
			uiCache,
			effectCache,
			animationCache,
			[this](int a_id) {TutorialRequest(a_id); },
			[this](std::string a_key) {WorldRequest(a_key); },
			input,
			serialize,
			prefabManager
		);

		world->InitWorld();
	}
	else if (a_key == "Test")
	{
		world = std::make_unique<TestWorld>(
			modelCache,
			uiCache,
			effectCache,
			animationCache,
			[this](int a_id) {TutorialRequest(a_id); },
			[this](std::string a_key) {WorldRequest(a_key); },
			input,
			serialize,
			prefabManager
		);

		world->InitWorld();
	}
	else if (a_key == "Proto")
	{
		world = std::make_unique<ProtoWorld>(
			modelCache,
			uiCache,
			effectCache,
			animationCache,
			[this](int a_id) {TutorialRequest(a_id); },
			[this](std::string a_key) {WorldRequest(a_key); },
			[this](int a_stage) {StageRequest(a_stage); },
			input,
			serialize,
			prefabManager,
			currentStage
		);

		world->InitWorld();
	}
	else if (a_key == "Tutorial")
	{
		world = std::make_unique<TutorialWorld>(
			modelCache,
			uiCache,
			effectCache,
			animationCache,
			[this](int a_id) {TutorialRequest(a_id); },
			[this](std::string a_key) {WorldRequest(a_key); },
			input,
			serialize,
			prefabManager
		);

		world->InitWorld();
	}
	else if (a_key == "Startup")
	{
		world = std::make_unique<StartupWorld>(
			modelCache,
			uiCache,
			effectCache,
			animationCache,
			[this](int a_id) {TutorialRequest(a_id); },
			[this](std::string a_key) {WorldRequest(a_key); },
			input,
			serialize,
			prefabManager
		);

		world->InitWorld();
	}
	else
	{
		ret = false;
	}

	return ret;
}

void GameScene::TutorialRequest(int a_id)
{
	tutorialRequests.push(a_id);
}

void GameScene::WorldRequest(std::string a_key)
{
	worldChangeRequests.push(a_key);
}

void GameScene::StageRequest(int a_stage)
{
	currentStage = a_stage;
}
