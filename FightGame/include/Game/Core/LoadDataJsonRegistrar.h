#pragma once

#include <string>

#include "Loading.h"

// Json‚ğ“Ç‚İ‚ñ‚Åó‚¯æ‚Á‚½LoadData‚É“o˜^‚·‚é
class LoadDataJsonRegistrar
{
public:
	// ƒf[ƒ^‚Ì•Û‘¶æ‚ğ“o˜^‚·‚é
	LoadDataJsonRegistrar(LoadDatas& a_loadDatas);

	// Json“à—e‚ğ‘S‚Ä“Ç‚İ‚ñ‚ÅLoadDatas‚É•Û‘¶
	bool RegisterFromManifest(const LoadManifestPaths& a_paths);

private:
	LoadDatas& loadDatas;
};
