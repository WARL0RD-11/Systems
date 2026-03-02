// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/HealthComponent.h"

#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "TimerManager.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UHealthComponent :: Heal(float Amount)
{
	if (Amount <= 0.f) return;

	Health = FMath::Clamp(Health + Amount, 0.f, MaxHealth);
	OnHealthChanged.Broadcast(Health, MaxHealth);

	if (HealthPopUp)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetOwner(), 0);
		if (!PC) return;

		RemovePopUp();

		ActivePopUp = CreateWidget<UUserWidget>(PC, HealthPopUp);
		ActivePopUp->AddToViewport(100);

		if (UWorld* World = GetOwner()->GetWorld())
		{
			World->GetTimerManager().ClearTimer(PopUpClearHandle);
			World->GetTimerManager().SetTimer(
				PopUpClearHandle, this, &ThisClass::RemovePopUp, PopDuration, false);
		}

	}
}

void UHealthComponent::RemovePopUp()
{
	if (ActivePopUp)
	{
		ActivePopUp->RemoveFromParent();
		ActivePopUp = nullptr;
	}
}
