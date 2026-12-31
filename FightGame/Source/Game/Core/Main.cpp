#include <memory>
#include <vector>
#include <iomanip>
#include <algorithm>

#include "Main.h"
#include "Geometory.h"
#include "Sprite.h"
#include "Input.h"
#include "Defines.h"
#include "ShaderList.h"
#include "imGui/imgui_impl_dx11.h"
#include "imGui/imgui_impl_win32.h"
#include "DebugConsole.h"
#include "Debug.h"
#include "GameData.h"

#include "GameScene.h"
#include "LoadScene.h"
#include "TestScene.h"
#include "CreateGameScene.h"

/// <summary>
/// 生成時のコンストラクタ
/// </summary>
MainGame::MainGame()
	: scene(nullptr)
	, pRTV(nullptr)
	, pDSV(nullptr)
	, fpsOldTime(0)
	, preExecTime(0)
	, processingTime(0.0f)
	, worstProcessingTime(0.0f)
	, totalProcessingTime(0.0f)
	, fpsCount(0)
	, isFixedCursor(true)
{
	// キャッシュ、入力、コンポーネント変換の初期化
	uiCache = UICache();
	modelCache = ModelCache();
	effectCache = EffectCache();
	animationCache = AnimationCache();
	input = Input();
	serialize = ComponentsSerialize();

}


/// <summary>
/// MainGameの初期化
/// 任意のタイミングで行えるように関数として分けている。
/// </summary>
void MainGame::Init()
{
	TestRegisterComponentType(serialize);

	// DirectX初期化	
	pRTV = GetDefaultRTV();
	pDSV = GetDefaultDSV();

	// 描画機能初期化
	Geometory::Init();
	Sprite::Init();
	ShaderList::Init();
	SetDepthTest(DEPTH_TEST_TRUE);

	// Load用ループを開始、内部で参照に対して右辺値を渡すことになるため、std::refを使用
	runningLoadLoop = true;	
	loadWorker = std::thread(
		WorkerLoop,
		std::ref(loadJobQueues),
		std::ref(loadResultQueues),
		std::ref(fontFileLoadCache),
		std::ref(serialize),
		std::ref(runningLoadLoop));
	

	// 読み込み開始
	loadManifestPaths.path = "Assets/Data/LoadData.json";
	ChangeScene("Load");

	// ゲーム機能の入力登録
	input.RegisterKey("GameEnd", VK_ESCAPE);
	// デバッグ入力登録
#ifdef _DEBUG
	input.RegisterKey("DebugConsole", VK_F1);
#endif
	
	
	// Soundの初期化
	InitSound();
	
	//初期化完了
	isInit = true;
}

/// <summary>
/// 終了処理
/// </summary>
void MainGame::Uninit()
{
	// そもそも正常に初期化されていなければ行わない。
	if (!isInit)
	{
		DebugMessage("初期化に失敗しているためメインループから抜けます。");
		return;
	}

	// 音を停止
	UninitSound();
	
	// Sceneや裏で回している機能を停止
	scene = nullptr;

	runningLoadLoop = false;
	loadWorker.detach();

	// 描画機能を終了
	ShaderList::Uninit();
	Sprite::Uninit();
	Geometory::Uninit();
}

/// <summary>
/// 事前更新処理
/// 毎フレーム本更新処理の前に呼ばれる
/// </summary>
/// <param name="deltaTime">前回フレームからの経過時間</param>
void MainGame::AdvanceUpdate(float deltaTime)
{
	input.UpdateInput();
	scene->AdvanceUpdate(deltaTime);
	LoadLoopUpdate();
}

/// <summary>
/// メインループ
/// 常に稼働し続け、ゲームの更新、描画処理を行う
/// </summary>
/// <param name="a_hwnd">ハンドル</param>
/// <param name="message"></param>
void MainGame::MainLoop(HWND a_hwnd, MSG& message)
{
	if (!isInit)
	{
		DebugMessage("初期化に失敗しているためメインループから抜けます。");
		return;
	}

	// ランダム初期化
	std::srand((unsigned)time(NULL));

	// FPS制御
	timeBeginPeriod(1);
	ResetFPS();


	// ゲームループ
	while (!IsEnd())
	{

		if (PeekMessage(&message, NULL, 0, 0, PM_NOREMOVE))
		{
			if (!GetMessage(&message, NULL, 0, 0))
			{
				break;
			}
			else
			{
				TranslateMessage(&message);
				DispatchMessage(&message);
			}
		}
		else
		{
			DWORD nowTime = timeGetTime();
			float diff = static_cast<float>(nowTime - preExecTime);
			if (diff >= 1000.0f / fFPS)
			{

				ImGui_ImplDX11_NewFrame();
				ImGui_ImplWin32_NewFrame();
				ImGui::NewFrame();


				AdvanceUpdate(diff);
				if (isFixedCursor)
				{
					SetCursorPos(kMouseFixedPosX, kMouseFixedPosY);
				}
				Update();
				Draw();
				PostFrameProcess();

				// FPSを更新
				preExecTime = nowTime;
				fpsCount++;
				// IMGUIを更新
				ImGui::EndFrame();

				float currentProcessingTime = static_cast<float>(timeGetTime() - nowTime);
				processingTime = currentProcessingTime;
				worstProcessingTime = std::max(currentProcessingTime, worstProcessingTime);
				totalProcessingTime += currentProcessingTime;

			}
			if (nowTime - fpsOldTime >= 1000)
			{
#ifdef _DEBUG
				float averageProcessingTime = (fpsCount > 0)
					? (totalProcessingTime / static_cast<float>(fpsCount))
					: 0.0f;
				DebugConsole::SetDrawPos(1, 2);
				std::cout << std::fixed << std::setprecision(1);
				std::cout << "FPS::" << fpsCount << std::endl;
				std::cout << "処理時間(直近)::" << processingTime << " ms" << std::endl;
				std::cout << "平均処理時間::" << averageProcessingTime << " ms" << std::endl;
				std::cout << "最悪処理時間::" << worstProcessingTime << " ms" << std::endl;
#endif
				fpsCount = 0;
				fpsOldTime = nowTime;
				worstProcessingTime = 0.0f;
				totalProcessingTime = 0.0f;
				processingTime = 0.0f;
			}
		}
	}

}

/// <summary>
/// ゲームが終了しているかどうかを返す
/// </summary>
/// <returns></returns>
bool MainGame::IsEnd()
{
	return isEnd;
}

/// <summary>
/// 裏で回してるロード処理から登録された
/// 読み込み結果を各キャッシュに登録する
/// </summary>
void MainGame::LoadLoopUpdate()
{
	// 各アセットの読み込み
	// モデル登録
	while (!loadResultQueues.model.IsEnpty())
	{
		ModelLoadResult result;
		if (loadResultQueues.model.TryPop(result)) // ifが機能してなかったので修正
		modelCache.RegisterModel(result.key, result.data);
	}

	// テクスチャ登録
	while (!loadResultQueues.texture.IsEnpty())
	{
		TextureLoadResult result;
		if (loadResultQueues.texture.TryPop(result))
		uiCache.RegisterTexture(result.key, result.data);
	}

	// エフェクト登録
	while (!loadResultQueues.effect.IsEnpty())
	{
		EffectLoadResult result;
		if (loadResultQueues.effect.TryPop(result) && result.effect) 
		effectCache.RegisterEffect(result.key, result.effect);
	}

	// テクスチャフォーマット登録
	while (!loadResultQueues.textFormat.IsEnpty())
	{
		TextFormatLoadResult result;
		if (loadResultQueues.textFormat.TryPop(result) && result.format)
		uiCache.RegisterTextFormat(result.key, result.format);
	}

	// UI化されたテクスチャ登録
	while (!loadResultQueues.textUI.IsEnpty())
	{
		TextUILoadResult result;
		if (loadResultQueues.textUI.TryPop(result))
			uiCache.RegisterTexture(result.key, result.data);
	}

	// JsonのPrefab登録
	while (!loadResultQueues.jsonPrefab.IsEnpty())
	{
		JsonPrefabLoadResult result;
		if (loadResultQueues.jsonPrefab.TryPop(result))
		{
			for (auto itScene : result.prefabScenes)
			{
				std::string sceneName = itScene.first;
				prefabManager.CreatePrefabScene(sceneName);

				for (auto itPrefab : itScene.second)
				{
					prefabManager.AddPrefab(sceneName, itPrefab);
				}
			}
		}
	}

	// Animation登録
	while (!loadResultQueues.animation.IsEnpty())
	{
		AnimationLoadResult result;
		if (loadResultQueues.animation.TryPop(result))
			animationCache.Register(result.key, std::move(result.animation));
	}

	// TODO Soundを読み込めるようにする
}

/// <summary>
/// 本更新
/// 毎フレーム呼ばれてSceneを更新する
/// </summary>
void MainGame::Update()
{
#ifdef _DEBUG
	if (input.IsRegisterTrigger("DebugConsole")) DebugConsole::ToggleConsole();
#endif
	scene->Update();

}

/// <summary>
/// 描画処理
/// 本更新後に呼ばれる
/// </summary>
void MainGame::Draw()
{
	// 初期化、対象設定
	BeginDrawDirectX();
	SetRenderTargets(1, &pRTV, pDSV);

	// Geometryのデバッグ描画
	DebugGeometoryDraw();

	// Sceneの初期化
	scene->Draw();

	// 描画終了
	EndDrawDirectX();


	// imGuiの描画
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	ImGui::UpdatePlatformWindows();
	ImGui::RenderPlatformWindowsDefault();

}

/// <summary>
/// 更新後の後処理
/// 本更新、描画終了後に呼ばれる
/// </summary>
void MainGame::PostFrameProcess()
{
	// Sceneのフレーム終了処理
	scene->PostFrameProcess();

	// Sceneが変更されるまでリクエストを確認
	while (!sceneChangeQueue.empty())
	{
		// キーを取得
		std::string key = sceneChangeQueue.front();
		sceneChangeQueue.pop();
		// Sceneを変更出来たらBreak
		if (ChangeScene(key))
		{
			// Queueは初期化する
			std::queue<std::string> empty;
			sceneChangeQueue.swap(empty);
			ResetFPS();
			break;
		}
	}

}

void MainGame::DebugGeometoryDraw()
{
		// 軸線の表示
#ifdef _DEBUG
	// グリッド作成
	DirectX::XMFLOAT4 lineColor(0.5f, 0.5f, 0.5f, 1.0f);
	float size = DEBUG_GRID_NUM * DEBUG_GRID_MARGIN;
	for (int i = 1; i <= DEBUG_GRID_NUM; ++i)
	{
		float grid = i * DEBUG_GRID_MARGIN;
		DirectX::XMFLOAT3 pos[2] = {
			DirectX::XMFLOAT3(grid, 0.0f, size),
			DirectX::XMFLOAT3(grid, 0.0f,-size),
		};
		Geometory::AddLine(pos[0], pos[1], lineColor);
		pos[0].x = pos[1].x = -grid;
		Geometory::AddLine(pos[0], pos[1], lineColor);
		pos[0].x = size;
		pos[1].x = -size;
		pos[0].z = pos[1].z = grid;
		Geometory::AddLine(pos[0], pos[1], lineColor);
		pos[0].z = pos[1].z = -grid;
		Geometory::AddLine(pos[0], pos[1], lineColor);
	}
	// 表示
	Geometory::DrawLines();

	// カメラの値
	static bool camAutoSwitch = false;
	static bool camUpDownSwitch = true;
	static float camAutoRotate = 1.0f;

	DirectX::XMVECTOR camPos;
	if (camAutoSwitch) {
		camAutoRotate += 0.01f;
	}
	camPos = DirectX::XMVectorSet(
		cosf(camAutoRotate) * 5.0f,
		3.5f * (camUpDownSwitch ? 1.0f : -1.0f),
		sinf(camAutoRotate) * 5.0f,
		0.0f);

	// ジオメトリ用カメラ初期化
	DirectX::XMFLOAT4X4 mat[2];
	DirectX::XMStoreFloat4x4(&mat[0], DirectX::XMMatrixTranspose(
		DirectX::XMMatrixLookAtLH(
			camPos,
			DirectX::XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f),
			DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f)
		)));
	DirectX::XMStoreFloat4x4(&mat[1], DirectX::XMMatrixTranspose(
		DirectX::XMMatrixPerspectiveFovLH(
			DirectX::XMConvertToRadians(60.0f), (float)SCREEN_WIDTH / SCREEN_HEIGHT, 0.1f, 1000.0f)
	));

	// 追加
	Geometory::SetView(mat[0]);
	Geometory::SetProjection(mat[1]);
#endif
}

/// <summary>
/// シーン切り替え
/// キーを受け取り対象が存在する場合切り替える
/// </summary>
/// <param name="a_key">シーンのキー</param>
/// <returns>変更が成功したか</returns>
bool MainGame::ChangeScene(std::string a_key)
{
	bool ret = true;
	if (a_key == "Load")
	{


		scene = make_unique<LoadScene>(
			[this](std::string a_key)
			{
				sceneChangeQueue.push(a_key);
			},
			loadJobQueues,
			loadManifestPaths,
			modelCache,
			uiCache,
			effectCache,
			animationCache,
			input,
			serialize,
			prefabManager
		);

	}
	else if (a_key == "Game")
	{
		scene.release();
		scene = make_unique<GameScene>(
			modelCache,
			uiCache,
			effectCache,
			animationCache,
			[this](std::string a_key)
			{
				sceneChangeQueue.push(a_key);
			},
			[this]()
			{
				isEnd = true;
			},
			[this]()
			{
				ResetFPS();
			},
			[this](bool a_isFixed)
			{
				bool cursor = !a_isFixed;
				ShowCursor(cursor);
				isFixedCursor = a_isFixed;
			},
			input,
			serialize,
			prefabManager
		);
	}
	else if (a_key == "End")
	{
	}
	else if (a_key == "Test")
	{
		scene = make_unique<TestScene>();
	}
	else if (a_key == "CreateGame")
	{
		ShowCursor(true);
		isFixedCursor = false;

		scene = make_unique<CreateGameScene>(
			modelCache,
			uiCache,
			effectCache,
			animationCache,
			input,
			serialize,
			prefabManager
		);
	}
	else
	{
		ret = false;
	}

	return ret;
}

/// <summary>
/// FPSの初期化
/// </summary>
void MainGame::ResetFPS()
{
	DWORD countStartTime = timeGetTime();
	preExecTime = countStartTime;
	fpsOldTime = countStartTime;
	float processingTime = 0.0f;
	int fpsCount = 0;
}

