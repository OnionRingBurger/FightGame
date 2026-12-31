#include "LoadDataJsonRegistrar.h"

#include <fstream>
#include <Windows.h>

#include "json.hpp"

namespace
{
	// UTF8から変換
	std::wstring Utf8ToWide(const std::string& a_utf8)
	{
		if (a_utf8.empty())
		{
			return std::wstring();
		}

		int size = MultiByteToWideChar(CP_UTF8, 0, a_utf8.c_str(), -1, nullptr, 0);
		if (size <= 0)
		{
			return std::wstring();
		}

		std::wstring result(static_cast<size_t>(size - 1), L'\0');
		MultiByteToWideChar(CP_UTF8, 0, a_utf8.c_str(), -1, &result[0], size);
		return result;
	}

	// どのモデルを読み込むかを取得
	void RegisterModelsFromJson(LoadDatas& a_loadDatas, const nlohmann::json& a_array)
	{
		if (!a_array.is_array())
		{
			return;
		}

		// データを取得
		for (const nlohmann::json& entry : a_array)
		{
			if (!entry.is_object())
			{
				continue;
			}
			if (!entry.contains("key") || !entry["key"].is_string())
			{
				continue;
			}

			std::string key = entry["key"].get<std::string>();
			float scale = entry.value("scale", 1.0f);
			a_loadDatas.model.push_back({ key, scale });
		}
	}

	// どのテクスチャを読み込むかを取得
	void RegisterTexturesFromJson(LoadDatas& a_loadDatas, const nlohmann::json& a_array)
	{
		if (!a_array.is_array())
		{
			return;
		}

		// データを取得
		for (const nlohmann::json& entry : a_array)
		{
			if (entry.is_string())
			{
				a_loadDatas.texture.push_back(entry.get<std::string>());
				continue;
			}

			if (!entry.is_object())
			{
				continue;
			}
			if (!entry.contains("key") || !entry["key"].is_string())
			{
				continue;
			}

			a_loadDatas.texture.push_back(entry["key"].get<std::string>());
		}
	}

	// どのエフェクトを読み込むかを取得
	void RegisterEffectsFromJson(LoadDatas& a_loadDatas, const nlohmann::json& a_array)
	{
		if (!a_array.is_array())
		{
			return;
		}

		// データを取得
		for (const nlohmann::json& entry : a_array)
		{
			if (!entry.is_object())
			{
				continue;
			}
			if (!entry.contains("key") || !entry["key"].is_string())
			{
				continue;
			}

			effectLoadData data;
			data.key = entry["key"].get<std::string>();
			data.magnificent = entry.value("magnificent", 1.0f);
			a_loadDatas.effect.push_back(data);
		}
	}

	// どのフォントを読み込むかを取得
	void RegisterTextFormatsFromJson(LoadDatas& a_loadDatas, const nlohmann::json& a_array)
	{
		if (!a_array.is_array())
		{
			return;
		}

		// データを取得
		for (const nlohmann::json& entry : a_array)
		{
			if (!entry.is_object())
			{
				continue;
			}
			if (!entry.contains("key") || !entry["key"].is_string())
			{
				continue;
			}

			textFormatData data;
			data.key = entry["key"].get<std::string>();
			data.useFile = entry.value("useFile", false);
			data.font = Utf8ToWide(entry.value("font", std::string()));
			data.fontFile = Utf8ToWide(entry.value("fontFile", std::string()));
			data.size = entry.value("size", 0.0f);
			a_loadDatas.textFormat.push_back(data);
		}
	}


	// どのテキストをUiとして読み込むかを取得
	void RegisterTextUIsFromJson(LoadDatas& a_loadDatas, const nlohmann::json& a_array)
	{
		if (!a_array.is_array())
		{
			return;
		}

		// データを取得
		for (const nlohmann::json& entry : a_array)
		{
			if (!entry.is_object())
			{
				continue;
			}
			if (!entry.contains("key") || !entry["key"].is_string())
			{
				continue;
			}

			textUILoadData data;
			data.key = entry["key"].get<std::string>();
			data.text = Utf8ToWide(entry.value("text", std::string()));
			data.formatKey = entry.value("formatKey", std::string());
			data.width = entry.value("width", 0.0f);
			data.height = entry.value("height", 0.0f);
			a_loadDatas.textUI.push_back(data);
		}
	}

	void RegisterAnimationFromJson(LoadDatas& a_loadDatas, const nlohmann::json& a_array)
	{
		if (!a_array.is_array())
		{
			return;
		}

		// データを取得
		for (const nlohmann::json& entry : a_array)
		{
			if (!entry.is_object())
			{
				continue;
			}
			if (!entry.contains("key") || !entry["key"].is_string())
			{
				continue;
			}

			AnimationLoadData data;
			data.key = entry["key"].get<std::string>();
			data.fileName = entry["fileName"].get<std::string>();
			a_loadDatas.animation.push_back(data);
		}
	}
}

// 外部から登録先を取得
LoadDataJsonRegistrar::LoadDataJsonRegistrar(LoadDatas& a_loadDatas)
	: loadDatas(a_loadDatas)
{
}

// Json内容を全て読み込んでLoadDatasに保存
bool LoadDataJsonRegistrar::RegisterFromManifest(const LoadManifestPaths& a_paths)
{
	// パスがない場合抜ける
	if (a_paths.path.empty())
	{
		return false;
	}

	// jsonを開く
	std::ifstream stream(a_paths.path);
	if (!stream.is_open())
	{
		return false;
	}
	nlohmann::json json;
	stream >> json;
	if (!json.is_object())
	{
		return false;
	}

	// 各要素を読み込む
	if (json.contains("models"))
	{
		RegisterModelsFromJson(loadDatas, json["models"]);
	}
	if (json.contains("textures"))
	{
		RegisterTexturesFromJson(loadDatas, json["textures"]);
	}
	if (json.contains("effects"))
	{
		RegisterEffectsFromJson(loadDatas, json["effects"]);
	}
	if (json.contains("textFormats"))
	{
		RegisterTextFormatsFromJson(loadDatas, json["textFormats"]);
	}
	if (json.contains("textUIs"))
	{
		RegisterTextUIsFromJson(loadDatas, json["textUIs"]);
	}
	if (json.contains("jsonPrefab") && json["jsonPrefab"].is_string())
	{
		loadDatas.jsonPrefab.push_back({ json["jsonPrefab"].get<std::string>() });
	}
	if (json.contains("animation"))
	{
		RegisterAnimationFromJson(loadDatas, json["animation"]);
	}

	return true;
}
