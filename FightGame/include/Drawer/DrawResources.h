#pragma once

#include "ShadowMap.h"
#include "Defines.h"

class DrawResources
{
public:
	DrawResources();
	~DrawResources();

	HRESULT Init();

	ShadowMap* GetShadowMap();
	const ShadowMap* GetShadowMap() const;

	void BeginShadowWrite();
	void EndShadowWrite();

private:
	ShadowMap m_shadowMap;
};
