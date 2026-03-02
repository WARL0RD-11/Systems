// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/ItemUseBehavior.h"
#include "ItemUse_ConsumeHeal.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, EditInlineNew)
class SYSTEMSSANDBOX_API UItemUse_ConsumeHeal : public UItemUseBehavior
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, Category = "Health")
	float HealAmount = 25.0f;

	virtual bool Use_Implementation(AActor* User, UInventoryComponent* Inventory, const UItemType* Type) override;


};
