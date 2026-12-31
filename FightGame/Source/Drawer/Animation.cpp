#include "Animation.h"
#include "Defines.h"



// 生成時アニメーションを生成
Animation::Animation(std::string fileName, AnimeCreateData& createData)
{

    // パスを生成
    std::string animationPath = kAnimationAssetPath + fileName;
    std::string fbxPath = animationPath + ".fbx";
    // 読み込み
    isSafeLoad = Load(fbxPath, createData);
    if (!isSafeLoad) return;

    // ハッシュ生成
    nodeHash = CreateNodeHash();
    
}


DirectX::XMMATRIX Animation::GetMeshBoneMatrix(int index) const
{
	return animeRuntime.transforms.at(index).matrix;
}

bool Animation::IsUseMesh(size_t meshHash)
{
	return true;
}


size_t Animation::CreateNodeHash()
{
	return size_t();
}

// アニメーション読み込み
bool Animation::Load(std::string filePath, AnimeCreateData &createData)
{
    // Assimpでデータを読み込み
    const aiScene* scene = static_cast<const aiScene*>(LoadAssimpScene(filePath.c_str()));
    if (!scene) {
        return false;
    }

    // 骨格ノードを読み込む
    nodeData = CreateNodeData(scene);

    // 骨格ノードと整合性が取れるようにアニメーションデータを読み込む
    animeRef = CreateSkeletonAnime(nodeData, scene, createData);

    return nodeData.isSafeLoad;
}


/*
* @brief Assimpでデータの読み込み
* @param[in] file 読み込み先パス
* @return aiSceneクラスへのポインタ
*/
const void* Animation::LoadAssimpScene(const char* file)
{


	// assimpの設定
	static Assimp::Importer importer;
	int flag = 0;
	flag |= aiProcess_Triangulate;
	flag |= aiProcess_FlipUVs;

	// assimpで読み込み
	importer.SetPropertyBool(AI_CONFIG_IMPORT_FBX_PRESERVE_PIVOTS, false);
	const aiScene* pScene = importer.ReadFile(file, flag);

	return pScene;
}



Animation::SkeletonAnimeRef Animation::CreateSkeletonAnime(
    const NodeData& data,
    const aiScene* scene,
    AnimeCreateData& createData)
{
	if (!scene)
	{
		return SkeletonAnimeRef();
	}

	// アニメーションチェック
	if (!scene->HasAnimations())
	{
		return SkeletonAnimeRef();
	}

	// アニメーションデータ確保
	aiAnimation* assimpAnime = scene->mAnimations[0];
	SkeletonAnimeRef anime;
	
	// アニメーション設定
	using XMVectorKey = std::pair<float, DirectX::XMVECTOR>;
	using XMVectorKeys = std::map<float, DirectX::XMVECTOR>;
	float fbxToGameFrame = static_cast<float>(assimpAnime->mTicksPerSecond);
	anime.info.totalTime = static_cast<float>(assimpAnime->mDuration) / fbxToGameFrame;
	anime.info.startTime = 0.0f;

	for (UINT channelIdx = 0; channelIdx < assimpAnime->mNumChannels; ++channelIdx)
	{
		// これから処理するチャンネルの情報を取得
		aiNodeAnim* assimpChannel = assimpAnime->mChannels[channelIdx];

		// Assimp側の名称からノード名のみ抽出
		std::string name = assimpChannel->mNodeName.data;

		// 対応するチャンネル(ボーン)を既存のノード内から探索
 		NodeIndex nodeIdx = nodeData.nameToNode.at(name.c_str());
		if (nodeIdx == -1) { continue; }

		// 読み取り済みのノードか探索
		AnimeChannels::iterator channelIt =
			std::find_if(anime.channels.begin(), anime.channels.end(),
				[nodeIdx](const AnimeChannel& val) {
					return val.node == nodeIdx;
				});

		// 始めて読み取るノードであれば新規追加
		if (channelIt == anime.channels.end())
		{
			anime.channels.push_back({});
			channelIt = anime.channels.end() - 1;
			channelIt->node = nodeIdx;
		}

		// 各キーの値を配列にコピー
		XMVectorKeys keys[3];
		AnimeTimeline& timeline = channelIt->timeline;
		// 位置
		for (UINT i = 0; i < assimpChannel->mNumPositionKeys; ++i)
		{
			aiVectorKey& key = assimpChannel->mPositionKeys[i];
			keys[0].insert(XMVectorKey(static_cast<float>(key.mTime) / fbxToGameFrame,
				DirectX::XMVectorSet(key.mValue.x, key.mValue.y, key.mValue.z, 0.0f)
			));
		}
		// 回転
		for (UINT i = 0; i < assimpChannel->mNumRotationKeys; ++i)
		{
			aiQuatKey& key = assimpChannel->mRotationKeys[i];
			keys[1].insert(XMVectorKey(static_cast<float>(key.mTime) / fbxToGameFrame,
				DirectX::XMVectorSet(key.mValue.x, key.mValue.y, key.mValue.z, key.mValue.w)));
		}
		// 拡縮
		for (UINT i = 0; i < assimpChannel->mNumScalingKeys; ++i)
		{
			aiVectorKey& key = assimpChannel->mScalingKeys[i];
			keys[2].insert(XMVectorKey(static_cast<float>(key.mTime) / fbxToGameFrame,
				DirectX::XMVectorSet(key.mValue.x, key.mValue.y, key.mValue.z, 0.0f)));
		}

		// 各タイムラインの先頭の参照を設定
		XMVectorKeys::iterator it[] = { keys[0].begin(), keys[1].begin(), keys[2].begin() };
		for (int i = 0; i < 3; ++i)
		{
			// キーが一つしかない場合は、参照終了
			if (keys[i].size() == 1)
				++it[i];
		}

#if 1 // 要素ごとにタイムラインを作成
		do
		{
			// 現状の参照位置で一番小さい時間を取得
			float time = anime.info.totalTime;
			for (int i = 0; i < 3; ++i)
			{
				if (it[i] != keys[i].end())
				{
					time = std::min(it[i]->first, time);
				}
			}

			// 時間に基づいて補間値を計算
			DirectX::XMVECTOR result[3];
			for (int i = 0; i < 3; ++i)
			{
				// 先頭のキーより小さい時間であれば、先頭の値を設定
				if (time < keys[i].begin()->first)
				{
					result[i] = keys[i].begin()->second;
				}
				// 最終キーより大きい時間であれば、最終の値を設定
				else if (keys[i].rbegin()->first <= time)
				{
					result[i] = keys[i].rbegin()->second;
					it[i] = keys[i].end();
				}
				// キー同士に挟まれた時間であれば、補間値を計算
				else
				{
					// 参照している時間と同じであれば、次の参照へキーを進める
					if (it[i]->first <= time)
					{
						++it[i];
					}

					// 補間値の計算
					XMVectorKeys::iterator prev = it[i];
					--prev;
					float rate = (time - prev->first) / (it[i]->first - prev->first);
					result[i] = DirectX::XMVectorLerp(prev->second, it[i]->second, rate);
				}
			}


			// キーが追加済みか判定
			AnimeTimeline::iterator timelineIt = timeline.find(time);
			if (timelineIt != timeline.end())
			{
				// キーの数に応じて値を更新
				if (assimpChannel->mNumPositionKeys > 1)
					DirectX::XMStoreFloat3(&timelineIt->second.translate, result[0]);
				if (assimpChannel->mNumRotationKeys > 1)
					DirectX::XMStoreFloat4(&timelineIt->second.quaternion, result[1]);
				if (assimpChannel->mNumScalingKeys > 1)
					DirectX::XMStoreFloat3(&timelineIt->second.scale, result[2]);
			}
			else
			{
				// 新しい値の追加
				AnimeTransform transform;
				DirectX::XMStoreFloat3(&transform.translate, result[0]);
				DirectX::XMStoreFloat4(&transform.quaternion, result[1]);
				DirectX::XMStoreFloat3(&transform.scale, result[2]);
				timeline.insert(AnimeKey(time, transform));
			}
		} while (it[0] != keys[0].end() || it[1] != keys[1].end() || it[2] != keys[2].end());
#else // 一括で作成
		// 各要素ごとのタイムラインではなく、すべての変換を含めたタイムラインの作成
		while (it[0] != keys[0].end() && it[1] != keys[1].end() && it[2] != keys[2].end())
		{
			// 現状の参照位置で一番小さい時間を取得
			float time = anime.info.totalTime;
			for (int i = 0; i < 3; ++i)
			{
				if (it[i] != keys[i].end())
				{
					time = std::min(it[i]->first, time);
				}
			}

			// 時間に基づいて補間値を計算
			DirectX::XMVECTOR result[3];
			for (int i = 0; i < 3; ++i)
			{
				// 先頭のキーより小さい時間であれば、先頭の値を設定
				if (time < keys[i].begin()->first)
				{
					result[i] = keys[i].begin()->second;
				}
				// 最終キーより大きい時間であれば、最終の値を設定
				else if (keys[i].rbegin()->first <= time)
				{
					result[i] = keys[i].rbegin()->second;
					it[i] = keys[i].end();
				}
				// キー同士に挟まれた時間であれば、補間値を計算
				else
				{
					// 参照している時間と同じであれば、次の参照へキーを進める
					if (it[i]->first <= time)
					{
						++it[i];
					}

					// 補間値の計算
					XMVectorKeys::iterator prev = it[i];
					--prev;
					float rate = (time - prev->first) / (it[i]->first - prev->first);
					result[i] = DirectX::XMVectorLerp(prev->second, it[i]->second, rate);
				}
			}

			// 指定時間に基づいたキーを追加
			AnimeTransform transform;
			DirectX::XMStoreFloat3(&transform.translate, result[0]);
			DirectX::XMStoreFloat4(&transform.quaternion, result[1]);
			DirectX::XMStoreFloat3(&transform.scale, result[2]);
			timeline.insert(AnimeKey(time, transform));
		}
#endif
	}


    return anime;
}

// 生成した大本のアニメーションデータの構造に合わせて変更可能な再生用データを作成
Animation:: SkeletonAnimeRuntime Animation::CreateSkeletonAnimeRuntime(const NodeData& data, const SkeletonAnimeRef& ref)
{
	// データを作成
	SkeletonAnimeRuntime runtimeData;

	// 初期化
	runtimeData.currentTime = ref.info.startTime;
	runtimeData.transforms.resize(data.nodes.size());
	SetAnimationMat(runtimeData, ref, data, 1.0f);

	return runtimeData;
}

void Animation::CalcAnimeTransform(SkeletonAnimeRuntime& setRuntime, const SkeletonAnimeRef& ref)
{
	// Transformを計算
	for (auto& channelIt : ref.channels)
	{
		// 更新する骨が無かったら抜ける
		if (channelIt.node == -1)
		{
			continue;
		}

		// タイムラインの設定がなければスキップ
		const AnimeTimeline& timeline = channelIt.timeline;
		if (timeline.empty()) { continue; }

		// 
		NodeIndex index = channelIt.node;
		float currentTime = setRuntime.currentTime + ref.info.startTime;

		AnimeTransform& transform = setRuntime.transforms.at(index).transform;

		// キーが一つしかない場合はそのまま使う
		if (timeline.size() <= 1)
		{
			transform = timeline.at(0);
		}
		// アニメーション処理
		else
		{
			// 再生時間が初期値値以下だったら最初のアニメーションを再生する
			if (currentTime <= ref.info.startTime)
			{
				AnimeTimeline::const_iterator startIt = timeline.upper_bound(ref.info.startTime);
				transform = startIt->second;
			}
			// 再生時間が最終値以上だったら最後のアニメーションを再生する
			else if (currentTime >= ref.info.totalTime)
			{
				AnimeTimeline::const_reverse_iterator endIt = timeline.crbegin();
				transform = endIt->second;
			}
			// 補完する
			else
			{
				AnimeTimeline::const_iterator nextIt = timeline.upper_bound(currentTime);
				AnimeTimeline::const_iterator startIt = nextIt;
				startIt--;
				float rate = (currentTime - startIt->first) / (nextIt->first - startIt->first);
				LerpTransform(transform, startIt->second, nextIt->second, rate);
			}
		}

	}
}

void Animation::CalcBone(SkeletonAnimeRuntime& setRuntime, NodeIndex index, const DirectX::XMMATRIX parent, const NodeData& nodeData)
{
	// 該当ノードの姿勢行列を計算
	NodeData::Node node = nodeData.nodes.at(index);
	AnimeMatData& data = setRuntime.transforms.at(index);
	DirectX::XMMATRIX T = DirectX::XMMatrixTranslationFromVector(DirectX::XMLoadFloat3(&data.transform.translate));
	DirectX::XMMATRIX R = DirectX::XMMatrixRotationQuaternion(DirectX::XMLoadFloat4(&data.transform.quaternion));
	DirectX::XMMATRIX S = DirectX::XMMatrixScalingFromVector(DirectX::XMLoadFloat3(&data.transform.scale));
	data.matrix = (S * R * T) * node.correctionMat * parent;

	// 子要素の姿勢を更新
	NodeData::Children::const_iterator it = node.children.begin();

	while (it != node.children.end())
	{
		CalcBone(setRuntime, *it, data.matrix, nodeData);
		++it;
	}
}




bool Animation::SetTime(float time, bool isLoop, float scale)
{
	bool isTimeOevr = false;

	// 時間を更新
	animeRuntime.currentTime = time;
	if (animeRuntime.currentTime > animeRef.info.totalTime)
	{
		isTimeOevr = true;

		if (isLoop)
		{
			float overTime = animeRuntime.currentTime - animeRef.info.totalTime;
			animeRuntime.currentTime = animeRef.info.startTime + overTime;
		}
	}

	// 一度リサイズする
	if (nodeData.nodes.size() != animeRuntime.transforms.size())
	{
		AnimeTransform initTransform =
		{
			DirectX::XMFLOAT3{0.0f, 0.0f, 0.0f},
			DirectX::XMFLOAT4{0.0f, 0.0f, 0.0f, 0.0f},
			DirectX::XMFLOAT3{1.0f, 1.0f, 1.0f}
		};
		DirectX::XMStoreFloat4(&initTransform.quaternion, DirectX::XMQuaternionIdentity());

		AnimeMatData initData
		{
			initTransform,
			DirectX::XMMatrixIdentity()
		};
		animeRuntime.transforms.resize(nodeData.nodes.size(), initData);


		// ノードを追加
		for (int i = 0; i < nodeData.nodes.size(); i++)
		{
			// ノードを取得
			NodeData::Node& node = nodeData.nodes.at(i);

			AnimeTransform bindTransform =
			{
				node.bindTransform.translate,
				node.bindTransform.quaternion,
				node.bindTransform.scale
			};

			AnimeMatData bindData
			{
				bindTransform,
				DirectX::XMMatrixIdentity()
			};
			animeRuntime.transforms.at(i) = bindData;
		}
	}

	// 姿勢を更新
	SetAnimationMat(animeRuntime, animeRef, nodeData, scale);

	return isTimeOevr;
}

bool Animation::IsAnimeEnd(float time, float& overTime) const
{
	overTime = 0.0f;

	// 再生時間内だった場合false;
	if (animeRef.info.totalTime >= time) return false;

	overTime = time - animeRef.info.totalTime;
	return true;
}

void Animation::SetAnimationMat(SkeletonAnimeRuntime& setRuntime, const SkeletonAnimeRef& ref, const NodeData& nodeData, float scale)
{

	// Transformを計算
	CalcAnimeTransform(setRuntime, ref);

	// 計算後のTransformから姿勢行列を計算
	CalcBone(setRuntime, 0, DirectX::XMMatrixScaling(scale, scale, scale), nodeData);

}

void Animation::LerpTransform(AnimeTransform& transform, const AnimeTransform& start, const AnimeTransform& end, float rate)
{
	// 0 開始数値
	// 1 終了数値
	// 2 結果
	DirectX::XMVECTOR trans[3][3] =
	{
		{DirectX::XMLoadFloat3(&start.translate), DirectX::XMLoadFloat3(&end.translate), DirectX::XMVECTOR()},
		{DirectX::XMLoadFloat4(&start.quaternion), DirectX::XMLoadFloat4(&end.quaternion), DirectX::XMVECTOR()},
		{DirectX::XMLoadFloat3(&start.scale), DirectX::XMLoadFloat3(&end.scale), DirectX::XMVECTOR()}
	};

	// 補完
	trans[0][2] = DirectX::XMVectorLerp(trans[0][0], trans[0][1], rate);
	trans[1][2] = DirectX::XMQuaternionSlerp(trans[1][0], trans[1][1], rate);
	trans[2][2] = DirectX::XMVectorLerp(trans[2][0], trans[2][1], rate);

	// 計算結果の格納
	DirectX::XMStoreFloat3(&transform.translate , trans[0][2]);
	DirectX::XMStoreFloat4(&transform.quaternion, trans[1][2]);
	DirectX::XMStoreFloat3(&transform.scale, trans[2][2]);
}

