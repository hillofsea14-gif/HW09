// NBGPlayerController.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "NBGPlayerController.generated.h"

class UNBGChatInput;
class UUserWidget;

/**
 * 
 */
UCLASS()
class NUMBERBASEBALLGAME_API ANBGPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ANBGPlayerController();

	virtual void BeginPlay() override;

	void SetChatMessageString(const FString& InChatMessageString);

	void PrintChatMessageString(const FString& InChatMessageString);

	UFUNCTION(Client, Reliable)
	void ClientRPCPrintChatMessageString(const FString& InChatMessageString);

	UFUNCTION(Server, Reliable)
	void ServerRPCPrintChatMessageString(const FString& InChatMessageString);

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> ResultWidgetClass;

	UPROPERTY()
	UUserWidget* CurrentResultWidget;

	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void OnShowResultWidget(const FString& WinnerName, bool bIsDraw, UUserWidget* CreatedWidget);

	UFUNCTION(BlueprintCallable, Category = "UI")
	void HideResultWidget();

	UFUNCTION(Client, Reliable)
	void ClientRPCHideResultWidget();

	UFUNCTION(Client, Reliable)
	void ClientShowResultWidget(const FString& WinnerName, bool bIsDraw);


protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UNBGChatInput> ChatInputWidgetClass;

	UPROPERTY()
	TObjectPtr<UNBGChatInput> ChatInputWidgetInstance;

	FString ChatMessageString;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> NotificationTextWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> NotificationTextWidgetInstance;


public:
	UPROPERTY(Replicated, BlueprintReadOnly)
	FText NotificationText;
	
};
