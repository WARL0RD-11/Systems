// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/ItemUse_Equip.h"
#include "Inventory/InventoryComponent.h"
#include "Items/ItemType.h"

bool UItemUse_Equip::Use_Implementation(AActor* User, UInventoryComponent* Inventory, const UItemType* Type)
{
	if (!User || !Inventory || !Type) return false;

	return Inventory->EquipItem(Type);
}
