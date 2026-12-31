#include "SkeletonNode.h"


DirectX::XMMATRIX MatrixFromAssimpMatrix(aiMatrix4x4 M)
{
	return DirectX::XMMatrixSet(
		M.a1, M.b1, M.c1, M.d1,
		M.a2, M.b2, M.c2, M.d2,
		M.a3, M.b3, M.c3, M.d3,
		M.a4, M.b4, M.c4, M.d4
	);
}

NodeData CreateNodeData(const aiScene* scene)
{
    NodeData data;

    // 再帰処理でAssimpのノード情報を読み取り
	using FuncRecurciveMakeNodes = std::function<NodeIndex(aiNode*, NodeIndex, DirectX::XMMATRIX)>;
	FuncRecurciveMakeNodes func = [&func, &data](aiNode* assimpNode, NodeIndex parent, DirectX::XMMATRIX mat)
	{
		// assimp側で階層情報が細かく分割されている場合の処理
		std::string name = assimpNode->mName.data;
		if (name.find("$AssimpFbx") != std::string::npos)
		{
			// 分割前のノードに到達するまで、各行列を掛け合わせていく
			DirectX::XMMATRIX transform = MatrixFromAssimpMatrix(assimpNode->mTransformation);
			mat = transform * mat;
			return func(assimpNode->mChildren[0], parent, mat);
		}

		// Assimpのノード情報を格納
		NodeData::Node node;
		node.name	= name;
		node.parent	= parent;
		node.children.resize(assimpNode->mNumChildren);
		node.correctionMat = mat;

		// 親から見た座標を登録
		DirectX::XMMATRIX transform = MatrixFromAssimpMatrix(assimpNode->mTransformation);
		DirectX::XMVECTOR translate;
		DirectX::XMVECTOR quaternion;
		DirectX::XMVECTOR scale;
		DirectX::XMMatrixDecompose(&scale, &quaternion, &translate, transform);

		DirectX::XMStoreFloat3(&node.bindTransform.translate, translate);
		DirectX::XMStoreFloat4(&node.bindTransform.quaternion, quaternion);
		DirectX::XMStoreFloat3(&node.bindTransform.scale, scale);

		// ノードの一覧に追加
		data.nodes.push_back(node);
		NodeIndex nodeIndex = static_cast<NodeIndex>(data.nodes.size() - 1);

		// 対応番号を登録
		data.nameToNode.insert({ node.name, nodeIndex });

		// 子要素の情報を追加
		for (UINT i = 0; i < assimpNode->mNumChildren; ++i)
		{
			data.nodes[nodeIndex].children[i] =
				func(assimpNode->mChildren[i], nodeIndex, DirectX::XMMatrixIdentity());
		}

		return nodeIndex;
	};

	// ノード作成
	func(scene->mRootNode, -1, DirectX::XMMatrixIdentity());

    // ハッシュ化
    // 今は仮置き
    data.nodeHash = 0;
    data.isSafeLoad = true;

    return  data;
}
