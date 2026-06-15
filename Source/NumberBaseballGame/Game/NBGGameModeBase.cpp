// NBGGameModeBase.cpp


#include "Game/NBGGameModeBase.h"

#include "NBGGameStateBase.h"
#include "Player/NBGPlayerController.h"
#include "EngineUtils.h"
#include "Player/NBGPlayerState.h"
#include "TimerManager.h"
#include "Player/NBGPlayerState.h"

void ANBGGameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	ANBGPlayerController* NBGPlayerController = Cast<ANBGPlayerController>(NewPlayer);
	if (IsValid(NBGPlayerController) == true)
	{
		NBGPlayerController->NotificationText = FText::FromString(TEXT("Connected to the game server."));

		AllPlayerControllers.Add(NBGPlayerController);

		ANBGPlayerState* NBGPS = NBGPlayerController->GetPlayerState<ANBGPlayerState>();
		if (IsValid(NBGPS) == true)
		{
			NBGPS->PlayerNameString = TEXT("Player") + FString::FromInt(AllPlayerControllers.Num());
		}

		ANBGGameStateBase* NBGGameStateBase = GetGameState<ANBGGameStateBase>();
		if (IsValid(NBGGameStateBase) == true)
		{
			NBGGameStateBase->MulticastRPCBroadcastLoginMessage(NBGPS->PlayerNameString);
		}
	}

	if (IsValid(NewPlayer) == true)
	{
		ANBGPlayerState* NBGPlayerState = NewPlayer->GetPlayerState<ANBGPlayerState>();
		if (IsValid(NBGPlayerState) == true)
		{
			PlayerCount++;

			FString AssignedName = FString::Printf(TEXT("Player%d"), PlayerCount);

			NBGPlayerState->PlayerNameString = AssignedName;

			NBGPlayerState->SetPlayerName(AssignedName);
		}
	}
}

FString ANBGGameModeBase::GenerateSecretNumber()
{
	TArray<int32> Numbers;
	for (int32 i = 1; i <= 9; ++i)
	{
		Numbers.Add(i);
	}

	FMath::RandInit(FDateTime::Now().GetTicks());
	Numbers = Numbers.FilterByPredicate([](int32 Num) { return Num > 0; });

	FString Result;
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Index = FMath::RandRange(0, Numbers.Num() - 1);
		Result.Append(FString::FromInt(Numbers[Index]));
		Numbers.RemoveAt(Index);
	}

	return Result;
}

bool ANBGGameModeBase::IsGuessNumberString(const FString& InNumberString)
{
	bool bCanPlay = false;

	do {

		if (InNumberString.Len() != 3)
		{
			break;
		}

		bool bIsUnique = true;
		TSet<TCHAR> UniqueDigits;
		for (TCHAR C : InNumberString)
		{
			if (FChar::IsDigit(C) == false || C == '0')
			{
				bIsUnique = false;
				break;
			}

			UniqueDigits.Add(C);
		}

		if (bIsUnique == false)
		{
			break;
		}

		bCanPlay = true;

	} while (false);

	return bCanPlay;
}

FString ANBGGameModeBase::JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString)
{
	int32 StrikeCount = 0, BallCount = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		if (InSecretNumberString[i] == InGuessNumberString[i])
		{
			StrikeCount++;
		}
		else
		{
			FString PlayerGuessChar = FString::Printf(TEXT("%c"), InGuessNumberString[i]);
			if (InSecretNumberString.Contains(PlayerGuessChar))
			{
				BallCount++;
			}
		}
	}

	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}

	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}

void ANBGGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	SecretNumberString = GenerateSecretNumber();

	UE_LOG(LogTemp, Error, TEXT("%s"), *SecretNumberString);

	ANBGGameStateBase* NBGGameState = GetGameState<ANBGGameStateBase>();
	if (IsValid(NBGGameState))
	{
		NBGGameState->MulticastRPCShowPlayBallWidget();
	}
}

void ANBGGameModeBase::PrintChatMessageString(ANBGPlayerController* InChattingPlayerController, const FString& InChatMessageString)
{
	if (GetWorldTimerManager().IsTimerActive(ResetTimerHandle))
	{
		return;
	}

	ANBGPlayerState* ChattingPlayerState = InChattingPlayerController->GetPlayerState<ANBGPlayerState>();
	if (IsValid(ChattingPlayerState))
	{
		if (ChattingPlayerState->CurrentGuessCount >= ChattingPlayerState->MaxGuessCount)
		{
			FString FinalChatMessage = InChatMessageString;
			if (IsValid(ChattingPlayerState) == true)
			{
				FinalChatMessage = ChattingPlayerState->GetPlayerInfoString() + TEXT(": ") + InChatMessageString;
			}

			for (TActorIterator<ANBGPlayerController> It(GetWorld()); It; ++It)
			{
				ANBGPlayerController* NBGPlayerController = *It;
				if (IsValid(NBGPlayerController))
				{
					NBGPlayerController->ClientRPCPrintChatMessageString(FinalChatMessage);
				}
			}
			return;
		}
	}

	int Index = InChatMessageString.Len() - 3;
	FString GuessNumberString = InChatMessageString.RightChop(Index);

	if (IsGuessNumberString(GuessNumberString) == true)
	{
		FString JudgeResultString = JudgeResult(SecretNumberString, GuessNumberString);

		IncreaseGuessCount(InChattingPlayerController);

		FString FinalMessageWithInfo = InChatMessageString;
		if (IsValid(ChattingPlayerState) == true)
		{
			FinalMessageWithInfo = ChattingPlayerState->GetPlayerInfoString() + TEXT(": ") + InChatMessageString;
		}

		for (TActorIterator<ANBGPlayerController> It(GetWorld()); It; ++It)
		{
			ANBGPlayerController* NBGPlayerController = *It;
			if (IsValid(NBGPlayerController) == true)
			{
				FString CombinedMessageString = FinalMessageWithInfo + TEXT(" -> ") + JudgeResultString;
				NBGPlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
			}
		}

		int32 StrikeCount = FCString::Atoi(*JudgeResultString.Left(1));
		JudgeGame(InChattingPlayerController, StrikeCount);
	}
	else
	{
		FString FinalChatMessage = InChatMessageString;
		if (IsValid(ChattingPlayerState) == true)
		{
			FinalChatMessage = ChattingPlayerState->GetPlayerInfoString() + TEXT(": ") + InChatMessageString;
		}

		for (TActorIterator<ANBGPlayerController> It(GetWorld()); It; ++It)
		{
			ANBGPlayerController* NBGPlayerController = *It;
			if (IsValid(NBGPlayerController) == true)
			{
				NBGPlayerController->ClientRPCPrintChatMessageString(FinalChatMessage);
			}
		}
	}
}
void ANBGGameModeBase::IncreaseGuessCount(ANBGPlayerController* InChattingPlayerController)
{
	ANBGPlayerState* NBGPS = InChattingPlayerController->GetPlayerState<ANBGPlayerState>();
	if (IsValid(NBGPS) == true)
	{
		NBGPS->CurrentGuessCount++;
	}
}

void ANBGGameModeBase::ResetGame()
{
	SecretNumberString = GenerateSecretNumber();
	UE_LOG(LogTemp, Error, TEXT("New Secret Number: %s"), *SecretNumberString);

	for (const auto& NBGPlayerController : AllPlayerControllers)
	{
		if (IsValid(NBGPlayerController))
		{
			ANBGPlayerState* NBGPS = NBGPlayerController->GetPlayerState<ANBGPlayerState>();
			if (IsValid(NBGPS))
			{
				NBGPS->CurrentGuessCount = 0;
			}

			NBGPlayerController->HideResultWidget();
		}
	}

	ResetTimerHandle.Invalidate();

	for (TActorIterator<ANBGPlayerController> It(GetWorld()); It; ++It)
	{
		ANBGPlayerController* NBGPC = *It;
		if (IsValid(NBGPC))
		{
			NBGPC->ClientRPCHideResultWidget();
		}
	}

	ANBGGameStateBase* NBGGameState = GetGameState<ANBGGameStateBase>();
	if (IsValid(NBGGameState))
	{
		NBGGameState->MulticastRPCShowPlayBallWidget();
	}
}

void ANBGGameModeBase::JudgeGame(ANBGPlayerController* InChattingPlayerController, int InStrikeCount)
{
	ANBGGameStateBase* NBGGameState = GetGameState<ANBGGameStateBase>();
	if (IsValid(NBGGameState) == false) return;

	if (3 == InStrikeCount)
	{
		ANBGPlayerState* WinnerState = InChattingPlayerController->GetPlayerState<ANBGPlayerState>();
		if (IsValid(WinnerState))
		{
			NBGGameState->MulticastRPCBroadcastGameResult(WinnerState->PlayerNameString, false);

			GetWorldTimerManager().SetTimer(ResetTimerHandle, this, &ANBGGameModeBase::ResetGame, 5.0f, false);
		}
		return;
	}

	bool bIsDraw = true;
	for (const auto& NBGPlayerController : AllPlayerControllers)
	{
		if (IsValid(NBGPlayerController))
		{
			ANBGPlayerState* NBGPS = NBGPlayerController->GetPlayerState<ANBGPlayerState>();
			if (IsValid(NBGPS))
			{
				if (NBGPS->CurrentGuessCount < NBGPS->MaxGuessCount)
				{
					bIsDraw = false;
					break;
				}
			}
			else
			{
				bIsDraw = false;
				break;
			}
		}
	}

	if (bIsDraw)
	{
		NBGGameState->MulticastRPCBroadcastGameResult(TEXT(""), true);

		GetWorldTimerManager().SetTimer(ResetTimerHandle, this, &ANBGGameModeBase::ResetGame, 5.0f, false);
	}
}

