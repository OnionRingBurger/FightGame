#include "DeleteComponentView.h"


DeleteComponentView::DeleteComponentView(
	TypeID id,
	const std::vector<Entity>& deleteEntities,
	const std::vector<std::pair<Entity, TypeID>>& deleteComponents,
	std::unordered_map<TypeID, std::shared_ptr<IComponentStorage>>& storages
)
{
	// ストレージを取得
	auto storageIt = storages.find(id);
	if (storageIt == storages.end()) return;
	std::shared_ptr<IComponentStorage> storage = storageIt->second;
	
	// 削除予定のEntityから対象コンポーネントを保持している場合対象に入れる
	for (auto it : deleteEntities)
	{
		if (!storage->Has(it)) continue;
		entities.push_back(it);
	}

	// 削除予定コンポーネント群から対象Entityを探索
	for (auto it : deleteComponents)
	{
		if (it.second != id) continue;
		entities.push_back(it.first);
	}
}


DeleteComponentView::iterator DeleteComponentView::begin()
{
	return entities.begin();
}

DeleteComponentView::iterator DeleteComponentView::end()
{
	return entities.end();
}
