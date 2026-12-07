#pragma once
#include "Chunk.h"
#include "SystemContext.h"
#include "ISystemResponse.h"

////////////////////////////////////////////////////
// プレイヤー独自の行動用システム
////////////////////////////////////////////////////

// プレイヤーの死亡処理
void PlayerDeadSystem(Chunk& a_chunk, const SystemContext& a_context, ISystemResponse& a_response);

// ジャンプシステム
void PlayerJumpSystem(Chunk& a_chunk, const SystemContext& a_context);

// 回復システム
void PlayerHealSystem(Chunk& a_chunk, const SystemContext& a_context);