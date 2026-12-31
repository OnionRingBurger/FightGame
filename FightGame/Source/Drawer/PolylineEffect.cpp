#include "PolylineEffect.h"

VertexShader*	PolylineEffect::m_pDefVS = nullptr;
PixelShader*	PolylineEffect::m_pDefPS = nullptr;
int				PolylineEffect::m_shaderRefCount = 0;
Texture*		PolylineEffect::m_pDefTex = nullptr;

/*
* @brief コンストラクタ
* @param[in] maxVertices 最大頂点数
*/
PolylineEffect::PolylineEffect(int maxVertices)
	: m_useVtxCount(0)
	, m_pTexture(nullptr)
	, m_normal(0.0f, 1.0f, 0.0f)
	, m_nextID(0)
{
	// 頂点データ作成
	m_pVertices = new Vertex[maxVertices];

	// 頂点バッファ作成
	MeshBuffer::Description desc = {};
	desc.pVtx = m_pVertices;
	desc.vtxSize = sizeof(Vertex);
	desc.vtxCount = maxVertices;
	desc.topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP;
	desc.isWrite = true;
	m_pMesh = new MeshBuffer();
	m_pMesh->Create(desc);

	// シェーダー参照更新
	++m_shaderRefCount;
	if (m_shaderRefCount > 1)
	{
		SetVertexShader(nullptr);
		SetPixelShader(nullptr);
		return;
	}

	// デフォルトシェーダー作成
	const char* VS = R"EOT(
struct VS_IN {
	float3 pos : POSITION0;
	float2 uv : TEXCOORD0;
	float4 color : COLOR0;
};
struct VS_OUT {
	float4 pos : SV_POSITION;
	float2 uv : TEXCOORD0;
	float4 color : COLOR0;
};
cbuffer Matrix : register(b0) {
	float4x4 view;
	float4x4 proj;
};
VS_OUT main(VS_IN vin) {
	VS_OUT vout;
	vout.pos = float4(vin.pos, 1.0f);
	vout.pos = mul(vout.pos, view);
	vout.pos = mul(vout.pos, proj);
	vout.uv = vin.uv;
	vout.color = vin.color;
	return vout;
})EOT";
	const char* PS = R"EOT(
struct PS_IN {
	float4 pos : SV_POSITION;
	float2 uv : TEXCOORD0;
	float4 color : COLOR0;
};
Texture2D tex : register(t0);
SamplerState samp : register(s0);
float4 main(PS_IN pin) : SV_TARGET {
	return tex.Sample(samp, pin.uv) * pin.color;
})EOT";
	BYTE color[] = { 255,255,255,255 };

	m_pDefVS = new VertexShader();
	m_pDefVS->Compile(VS);
	m_pDefPS = new PixelShader();
	m_pDefPS->Compile(PS);
	m_pDefTex = new Texture();
	m_pDefTex->Create(DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, color);
	SetVertexShader(nullptr);
	SetPixelShader(nullptr);
	SetTexture(nullptr);
}

/*
* @brief デストラクタ
*/
PolylineEffect::~PolylineEffect()
{
	delete m_pMesh;
	delete[] m_pVertices;

	// シェーダー参照数更新
	-- m_shaderRefCount;
	if (m_shaderRefCount <= 0)
	{
		// シェーダー削除
		delete m_pDefVS;
		delete m_pDefPS;
		delete m_pDefTex;
	}
}

/*
* @brief トレイルを更新できるかどうか
*/
bool PolylineEffect::HaveTrail()
{
	return m_lines.size() != 0;
}

/*
* @brief 更新処理
*/
void PolylineEffect::Update()
{
	// デフォルトでは処理なし
}

/*
* @brief 描画処理
*/
void PolylineEffect::Draw()
{

	// 制御点と頂点データの更新
	for (auto& lineIt : m_lines)
	{
		// 制御点の更新
		ControlPoints& points = lineIt.second.controlPoints;
		UpdateControlPoints(lineIt.first, points);

		// 頂点の更新
		Vertex* pVtx = lineIt.second.ptr;
		ControlPoints::const_iterator it = points.cbegin();
		while (it != points.cend())
		{
			// 制御点に紐づく頂点に一旦値を設定
			UINT pointIdx = static_cast<UINT>(it - points.cbegin());
			pVtx[0].pos = it->pos;
			pVtx[0].color = it->color;
			pVtx[0].uv.x = lineIt.second.uvOffset.x + lineIt.second.uvScale.x * pointIdx / (points.size() - 1);
			pVtx[0].uv.y = lineIt.second.uvOffset.y;
			pVtx[1] = pVtx[0];

			// 前後の制御点から、頂点の配置位置を計算
			DirectX::XMVECTOR vPrev = DirectX::XMLoadFloat3(&(it - (pointIdx ? 1 : 0))->pos);
			DirectX::XMVECTOR vNext = DirectX::XMLoadFloat3(
				&(it + (pointIdx + 1 == points.size() ? 0 : 1))->pos);
			DirectX::XMVECTOR vNormal = DirectX::XMLoadFloat3(&m_normal);
			DirectX::XMVECTOR vDir = DirectX::XMVectorSubtract(vNext, vPrev);
			vNormal = DirectX::XMVector3Normalize(vNormal);
			vDir = DirectX::XMVector3Normalize(vDir);
			vDir = DirectX::XMVector3Normalize(DirectX::XMVector3Cross(vNormal, vDir));
			vDir = DirectX::XMVectorScale(vDir, it->bold);
			DirectX::XMFLOAT3 dir;
			DirectX::XMStoreFloat3(&dir, vDir);
			pVtx[0].pos.x += dir.x;
			pVtx[0].pos.y += dir.y;
			pVtx[0].pos.z += dir.z;
			pVtx[1].pos.x -= dir.x;
			pVtx[1].pos.y -= dir.y;
			pVtx[1].pos.z -= dir.z;

			// 片頂点のuv値を調整
			pVtx[1].uv.y = lineIt.second.uvOffset.y + lineIt.second.uvScale.y;
			

			// 次の制御点
			pVtx += 2;
			++it;
		}
	}

	auto it = m_lines.begin();
	while(++it != m_lines.end())
	{
		Vertex* pVtx = it->second.ptr;
		*(pVtx - 1) = *pVtx;
		*(pVtx - 2) = *(pVtx - 3);
	}

	// 更新された頂点データをもとにバッファを更新
	m_pMesh->Write(m_pVertices);

	// 描画
	m_pVS->Bind();
	m_pPS->Bind();
	m_pVS->WriteBuffer(0, m_matrix);
	m_pPS->SetTexture(0, m_pTexture);
	m_pMesh->Draw(m_useVtxCount);
}

void PolylineEffect::SetView(DirectX::XMFLOAT4X4 view)
{
	m_matrix[0] = view;
}
void PolylineEffect::SetProjection(DirectX::XMFLOAT4X4 proj)
{
	m_matrix[1] = proj;
}
void PolylineEffect::SetNormal(DirectX::XMFLOAT3 normal)
{
	m_normal = normal;
}
void PolylineEffect::SetTexture(Texture* pTexture)
{
	if (pTexture)
		m_pTexture = pTexture;
	else
		m_pTexture = m_pDefTex;
}
void PolylineEffect::SetVertexShader(VertexShader* vs)
{
	if (vs)
		m_pVS = vs;
	else
		m_pVS = m_pDefVS;
}
void PolylineEffect::SetPixelShader(PixelShader* ps)
{
	if (ps)
		m_pPS = ps;
	else
		m_pPS = m_pDefPS;
}

PolylineEffect::LineID PolylineEffect::AddLine(int controlPointNum, DirectX::XMFLOAT3 startPos, int atlasSize, int atlasIndex)
{

	// 残りの頂点数を計算
	MeshBuffer::Description desc = m_pMesh->GetDesc();
	if (desc.vtxCount < static_cast<UINT>(m_useVtxCount + controlPointNum * 2 + SYUKUTAI))
	{
		return LINE_NONE;
	}

	// 縮退ポリゴン用の頂点を追加するか確認
	if (!m_lines.empty())
	{
		m_useVtxCount += SYUKUTAI;
	}

	LineID id = m_nextID;
	++m_nextID;
	// ポリラインデータの生成
	Line line;
	line.controlPoints.resize(controlPointNum);
	InitControlPoints(static_cast<LineID>(m_lines.size()), line.controlPoints, startPos);
	float uvAtlasScale = 1.0f / ((float)atlasSize);
	line.uvScale = DirectX::XMFLOAT2(uvAtlasScale, uvAtlasScale);
	line.uvOffset = DirectX::XMFLOAT2(
		uvAtlasScale * (float)(atlasIndex % atlasSize),
		uvAtlasScale * (float)(atlasIndex / atlasSize)
	);
	line.ptr = m_pVertices + m_useVtxCount;
	m_lines.insert({ id, line });

	// 使用済み頂点数の更新
	m_useVtxCount += controlPointNum * 2;
	return id;
}

void PolylineEffect::DeleteLine(LineID id)
{
	// 削除位置のイテレータを取得
	std::map<LineID, Line>::iterator it = m_lines.find(id);
	if (it == m_lines.end()) return;

	// 頂点数を更新
	m_useVtxCount -= it->second.controlPoints.size() * 2;
	if(m_lines.size() != 1) m_useVtxCount -= SYUKUTAI;

	// 次のLineのポインタ位置
	Vertex* nextPtr = it->second.ptr;

	// ポインタを更新
	while (++it != m_lines.end())
	{
		// 頂点の仕様位置を変更
		it->second.ptr = nextPtr;

		// 次の頂点位置を変更
		nextPtr += it->second.controlPoints.size() * 2;
		nextPtr += SYUKUTAI;
	}

	// 指定されたLineを削除する
	m_lines.erase(id);
}


/*
* @brief 制御点の初期化
* @param[in] id ポリラインID
* @param[out] controlPoints ポリラインを制御する位置情報
*/
void PolylineEffect::InitControlPoints(LineID id, ControlPoints& controlPoints, DirectX::XMFLOAT3 startPos)
{
	ControlPoints::iterator it = controlPoints.begin();
	while (it != controlPoints.cend())
	{
		it->pos = startPos;
		it->normal = DirectX::XMFLOAT3(0.0f, 1.0f, 0.0f);
		it->bold = 0.0f;
		it->color = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
		++it;
	}
}
