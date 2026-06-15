// NBGGameStateBase.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "NBGGameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class NUMBERBASEBALLGAME_API ANBGGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastLoginMessage(const FString& InNameString = FString(TEXT("XXXXXXX")));

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastGameResult(const FString& WinnerName, bool bIsDraw);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCShowPlayBallWidget();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> PlayBallWidgetClass;
};
