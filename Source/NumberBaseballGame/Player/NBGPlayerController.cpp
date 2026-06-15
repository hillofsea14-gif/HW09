// NBGPlayerController.cpp


#include "Player/NBGPlayerController.h"

#include "UI/NBGChatInput.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NumberBaseballGame.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Game/NBGGameModeBase.h"
#include "NBGPlayerState.h"
#include "Net/UnrealNetwork.h"

ANBGPlayerController::ANBGPlayerController()
{
	bReplicates = true;
}

void ANBGPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController() == false)
	{
		return;
	}

	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	if (IsValid(ChatInputWidgetClass) == false)
	{
		return;
	}
	ChatInputWidgetInstance = CreateWidget<UNBGChatInput>(this, ChatInputWidgetClass);

	if (IsValid(ChatInputWidgetInstance) == false)
	{
		return;
	}
	ChatInputWidgetInstance->AddToViewport();

	if (IsValid(NotificationTextWidgetClass) == true)
	{
		NotificationTextWidgetInstance = CreateWidget<UUserWidget>(this, NotificationTextWidgetClass);
		if (IsValid(NotificationTextWidgetInstance) == true)
		{
			NotificationTextWidgetInstance->AddToViewport();
		}
	}
}

void ANBGPlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;

	if (IsLocalController() == true)
	{
		ANBGPlayerState* NBGPS = GetPlayerState<ANBGPlayerState>();
		if (IsValid(NBGPS) == true)
		{
			ServerRPCPrintChatMessageString(InChatMessageString);
		}
	}
}

void ANBGPlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	/* µð¹ö±ë ·Î±×
	FString NetModeString = NBGFunctionLibrary::GetNetModeString(this);
	FString CombinedMessageString = FString::Printf(TEXT("%s: %s"), *NetModeString, *InChatMessageString);
	NBGFunctionLibrary::MyPrintString(this, CombinedMessageString, 10.f);
	*/

	NBGFunctionLibrary::MyPrintString(this, InChatMessageString, 10.f);
}

void ANBGPlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, NotificationText);
}

void ANBGPlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	PrintChatMessageString(InChatMessageString);
}

void ANBGPlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		ANBGGameModeBase* NBGGM = Cast<ANBGGameModeBase>(GM);
		if (IsValid(NBGGM) == true)
		{
			NBGGM->PrintChatMessageString(this, InChatMessageString);
		}
	}
}


void ANBGPlayerController::ClientShowResultWidget_Implementation(const FString& WinnerName, bool bIsDraw)
{
	if (IsLocalController() == false) return;

	if (CurrentResultWidget)
	{
		HideResultWidget();
	}

	if (IsValid(ResultWidgetClass) == true)
	{
		CurrentResultWidget = CreateWidget<UUserWidget>(this, ResultWidgetClass);

		if (IsValid(CurrentResultWidget) == true)
		{
			OnShowResultWidget(WinnerName, bIsDraw, CurrentResultWidget);

			CurrentResultWidget->AddToViewport();
		}
	}
}

void ANBGPlayerController::HideResultWidget()
{
	if (IsValid(CurrentResultWidget) == true)
	{
		CurrentResultWidget->RemoveFromParent();
		CurrentResultWidget = nullptr;
	}
}

void ANBGPlayerController::ClientRPCHideResultWidget_Implementation()
{
	HideResultWidget();
}