#pragma once
#include "Importer.hpp"
#include <vector>
#include "DirectX.h"
#include "DirectXMath.h"
#include "scene.h"

using NodeIndex = int; 

struct NodeData
{
	// 初期化＆生成
	NodeData() = default;

	// 子ノード
	using Children = std::vector<NodeIndex>;

	struct BindTransform
	{
		DirectX::XMFLOAT3 translate;
		DirectX::XMFLOAT4 quaternion;
		DirectX::XMFLOAT3 scale;
	};

	// 階層情報
	struct Node
	{
		std::string			name;		// 階層名
		NodeIndex			parent;		// 親ボーン
		Children			children;	// 子ボーン
		DirectX::XMMATRIX	correctionMat; // 通常の行列だけでは保持しきれないFBX変位の補正
		BindTransform bindTransform;    // 親ノードから見たローカル変位
	};
	using Nodes = std::vector<Node>;
	using NameToNodeIndex = std::unordered_map<std::string, NodeIndex>;
	
	// ノード本体
	Nodes nodes;

	// 名前に対応するノード番号
	NameToNodeIndex nameToNode;


	size_t nodeHash;
	// 正常にロードできたかどうか
	bool isSafeLoad;

};

// 純粋なノードデータを生成する関数。
// 共通の手続きでクラス間をまたいでも同じフォーマットでモデルを使えるようにするために関数化
NodeData CreateNodeData(const aiScene* scene);
