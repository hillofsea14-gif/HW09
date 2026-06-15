// NBGGameStateBase.cpp


#include "Game/NBGGameStateBase.h"

#include "Kismet/GameplayStatics.h"
#include "Player/NBGPlayerController.h"
#include "Engine/World.h"
#include "Blueprint/UserWidget.h"

void ANBGGameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	if (HasAuthority() == false)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (IsValid(PC) == true)
		{
			ANBGPlayerController* NBGPC = Cast<ANBGPlayerController>(PC);
			if (IsValid(NBGPC) == true)
			{
				FString NotificationString = InNameString + TEXT(" has joined the game.");
				NBGPC->PrintChatMessageString(NotificationString);
			}
		}
	}
}

void ANBGGameStateBase::MulticastRPCBroadcastGameResult_Implementation(const FString& WinnerName, bool bIsDraw)
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (IsValid(PC))
	{
		ANBGPlayerController* NBGPS = Cast<ANBGPlayerController>(PC);
		if (NBGPS)
		{
			NBGPS->ClientShowResultWidget(WinnerName, bIsDraw);
		}
	}
}

void ANBGGameStateBase::MulticastRPCShowPlayBallWidget_Implementation()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (IsValid(PC) && PC->IsLocalController() && IsValid(PlayBallWidgetClass))
	{
		UUserWidget* PlayBallWidget = CreateWidget<UUserWidget>(PC, PlayBallWidgetClass);
		if (IsValid(PlayBallWidget))
		{
			PlayBallWidget->AddToViewport();
		}
	}
}
