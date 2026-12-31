#pragma once
#include "Chunk.h"
#include "SystemContext.h"
#include "AIManager.h"
#include "ComponentsSerialize.h"
#include "SystemResponse.h"

void FadeUISystem(Chunk& a_chunk, const SystemContext& a_context);

void CreateEffectSystem(Chunk& a_chunk, const SystemContext& a_context);

void TrailSystem(Chunk& a_chunk, const SystemContext& a_context);

void TrailInitSystem(Chunk& a_chunk, SystemContext& a_context);

void UIMoveSystem(Chunk& a_chunk, const SystemContext& a_context);

void UVMoveSystem(Chunk& a_chunk, const SystemContext& a_context);

void HPGaugeSystem(Chunk& a_chunk, const SystemContext& a_context);

void SpriteAnimationSystem(Chunk& a_chunk, const SystemContext& a_context);

void SpawnEfkEffectAreaSystem(Chunk& a_chunk, const SystemContext& a_context);

void SpawnEfkEffectSystem(Chunk& a_chunk, const SystemContext& a_context);

void UpdateEfkEffectSystem(Chunk& a_chunk, const SystemContext& a_context);

void UILerpSystem(Chunk& a_chunk, const SystemContext& a_context);

void UIShakeSystem(Chunk& a_chunk, const SystemContext& a_context);

void UIRailFlySystem(Chunk& a_chunk, const SystemContext& a_context);

void StartUISystem(Chunk& a_chunk, const SystemContext& a_context);

void SoundSystem(Chunk& a_chunk, const SystemContext& a_context);

void CreateTutorialTextSystem(Chunk& a_chunk, const SystemContext& a_context);

void UITextBoxCursorSystem(Chunk& a_chunk, const SystemContext& a_context);

void CursorSelectSystem(Chunk& a_chunk, const SystemContext& a_context, SystemResponse& a_response, AIManager& a_aiManager, ComponentsSerialize& a_serialize);

void DecalDrawSystem(Chunk& a_chunk, const SystemContext& a_context);

void ControllerInputUISystem(Chunk& a_chunk, const SystemContext& a_context);

void UpdateWaveSystem(Chunk& a_chunk, const SystemContext& a_context);

void EffectSpawnerSystem(Chunk& a_chunk, const SystemContext& a_context);