// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/ItemUseBehavior.h"
#include "ItemUse_Equip.generated.h"

/**
 * 
 */

class UInventoryComponent;
class UItemType;

UCLASS(Blueprintable, EditInlineNew)
class SYSTEMSSANDBOX_API UItemUse_Equip : public UItemUseBehavior
{
	GENERATED_BODY()

public:
	virtual bool Use_Implementation(AActor* User, UInventoryComponent* Inventory, const UItemType* Type) override;
};
