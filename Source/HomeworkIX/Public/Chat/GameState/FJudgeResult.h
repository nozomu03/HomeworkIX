#pragma once

#include "FJudgeResult.generated.h"

USTRUCT()
struct FJudgeResult
{
	GENERATED_BODY()
	
public:
	UPROPERTY()
	int32 StrikeCount;
	UPROPERTY()
	int32 BallCount;
};
