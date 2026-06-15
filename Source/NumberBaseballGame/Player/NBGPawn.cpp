// NBGPawn.cpp


#include "Player/NBGPawn.h"
#include "NumberBaseballGame.h"


void ANBGPawn::BeginPlay()
{
	Super::BeginPlay();
	
	FString NetRoleString = NBGFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("NBGPawn::BeginPlay() %s [%s]"), *NBGFunctionLibrary::GetNetModeString(this), *NetRoleString);
	NBGFunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}

void ANBGPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	FString NetRoleString = NBGFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("NBGPawn::PossessedBy() %s [%s]"), *NBGFunctionLibrary::GetNetModeString(this), *NetRoleString);
	NBGFunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}


