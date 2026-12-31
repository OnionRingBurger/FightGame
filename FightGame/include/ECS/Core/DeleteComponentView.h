#pragma once

#include "ECSTypes.h"
#include <unordered_set>
#include <unordered_map>
#include <memory>
#include <tuple>
#include "IComponentStorage.h"


class DeleteComponentView
{
public:

	// コンストラクタ
	DeleteComponentView(
		TypeID id,
		const std::vector<Entity>& deleteEntities,
		const std::vector<std::pair<Entity, TypeID>>& deleteComponents,
		std::unordered_map<TypeID, std::shared_ptr<IComponentStorage>>& storages
	);
	
	// デストラクタ
	~DeleteComponentView() = default;

	using iterator = std::vector<Entity>::iterator;

	// イテレータ取得
	iterator begin();
	iterator end();

private:
	std::vector<Entity> entities;
};
