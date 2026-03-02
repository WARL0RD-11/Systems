// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/ItemUse_ConsumeHeal.h"
#include "Inventory/InventoryComponent.h"
#include "Player/HealthComponent.h"
#include "Engine/Engine.h"

#include "Gameframework/PlayerController.h"


bool UItemUse_ConsumeHeal::Use_Implementation(AActor* User, UInventoryComponent* Inventory, const UItemType* Type)
{
	if (!User || !Inventory || !Type) return false;

	UHealthComponent* m_HealthComp = User->FindComponentByClass<UHealthComponent>();
	if (!m_HealthComp) return false;

	if (!Inventory->RemoveItem(Type, 1)) return false;

	m_HealthComp->Heal(HealAmount);

	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 1.25f, FColor::Green, TEXT("MEDKIT USED: Healed!"));

	return true;
}