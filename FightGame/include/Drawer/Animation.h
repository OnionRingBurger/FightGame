#pragma once
#include <string>
#include "DirectX.h"
#include "DirectXMath.h"
#include "SkeletonNode.h"
#include <memory>
#include "Importer.hpp"
#include "postprocess.h"

#include "scene.h"

struct AnimeCreateData
{
};


class Animation
{
public:
    // アニメーション生成、コンストラクタで読み込む
    Animation(std::string fileName, AnimeCreateData& createData);


    // 各メッシュの移動を返す
    DirectX::XMMATRIX GetMeshBoneMatrix(int index) const;

    // メッシュ
    bool IsUseMesh(size_t meshHash);

    // 再生機能
    bool SetTime(float time, bool isLoop, float scale = 1.0f);

    // 再生時間からアニメーションが終了するかどうかを返す
    bool IsAnimeEnd(float time, float& overTime) const;


private:


    // アニメの再生時間
    using AnimeTime = float;

	// アニメーション再生情報
	struct AnimePlayInfo
	{
		AnimeTime		startTime;	// 再生開始時間
		AnimeTime		totalTime;	// 最大再生時間
		bool			isLoop;		// ループ指定
	};

	//===== アニメーション =====
	// アニメーションの変換情報
	struct AnimeTransform
	{
		DirectX::XMFLOAT3	translate;
		DirectX::XMFLOAT4	quaternion;
		DirectX::XMFLOAT3	scale;
	};

    struct AnimeMatData
    {
        AnimeTransform transform;
        DirectX::XMMATRIX matrix;
    };

	using AnimeKey			= std::pair<AnimeTime, AnimeTransform>;
	using AnimeTimeline		= std::map<AnimeTime, AnimeTransform>;
	using AnimeMatDatas	= std::vector<AnimeMatData>;

	// アニメーションとノードの関連付け情報
	struct AnimeChannel
	{
		NodeIndex		node;		// 対応するノード
		AnimeTimeline	timeline;	// ノードに付随するアニメーション情報
	};
	using AnimeChannels = std::vector<AnimeChannel>;

    // アニメーションの元情報
    struct SkeletonAnimeRef
    {
        AnimePlayInfo info;
        AnimeChannels channels;	// 変換情報
    };

    // 実際に変更するアニメーションの情報
    struct SkeletonAnimeRuntime
    {
        float currentTime; // 再生時間
        AnimeMatDatas transforms; // ノード毎の変位
    };




    // 関節群を識別するためのハッシュ値
    size_t nodeHash;
    // アニメーションによる変更後の関節群

    // ノードデータ
    NodeData nodeData;

    // ロードできているか
    bool isSafeLoad;

    // アニメーションの大本データ
    SkeletonAnimeRef animeRef;

    // アニメーションのランタイムデータ
    SkeletonAnimeRuntime animeRuntime;



    // 初期化に使う処理

    // ハッシュ作成
    size_t CreateNodeHash();

    // 読み込み
    bool Load(std::string filePath, AnimeCreateData& createData);


    SkeletonAnimeRef CreateSkeletonAnime(const NodeData& data, const aiScene* scene, AnimeCreateData& createData);
    SkeletonAnimeRuntime CreateSkeletonAnimeRuntime(const NodeData& data, const SkeletonAnimeRef& animeRef);

    void CalcAnimeTransform(SkeletonAnimeRuntime& setRuntime, const SkeletonAnimeRef& ref);
    void CalcBone(SkeletonAnimeRuntime& setRuntime, NodeIndex index, const DirectX::XMMATRIX parent, const NodeData& nodeData);

    // 読み込み用処理
    // assimpでデータを読み込み
    const void* LoadAssimpScene(const char* file);

    void SetAnimationMat(SkeletonAnimeRuntime& setRuntime, const SkeletonAnimeRef& ref, const NodeData& nodeData, float scale);

    void LerpTransform(AnimeTransform& transform, const AnimeTransform& start, const AnimeTransform& end, float rate);
};
