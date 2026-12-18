// E-stage: placeholder native getters used by ported BP classes until reconstructed from decompilation.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"

// ---- placeholder native getters (not reconstructed from decompilation) ----
uint8 inline PBGetMatchResult(const APBPlayerState* PS) { return 0; } // TODO(E): real GetMatchResult unknown; returns 0 (Win)
uint8 inline PBGetTeamEnum(const APBPlayerState* PS) { return 0; } // TODO(E)
int32 inline PBGetTeamNum(const APBPlayerState* PS) { return PS ? PS->MyCampID : 0; } // approximation: MyCampID
int32 inline PBGetTeamID(const APBPlayerState* PS) { return PS ? PS->MyCampID : 0; } // approximation: MyCampID
TArray<int32> inline PBGetTeamMatchScores(const APBGameState* GS) { return GS ? GS->TeamMatchScores : TArray<int32>(); } // approximation: TeamMatchScores field


