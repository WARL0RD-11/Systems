// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "ItemUseBehavior.generated.h"

/**
 * 
 */

class UInventoryComponent;
class UItemType;


UCLASS(Abstract, Blueprintable, EditInlineNew, DefaultToInstanced)
class SYSTEMSSANDBOX_API UItemUseBehavior : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, Category = "Item")
	bool Use(AActor* User, UInventoryComponent* Inventory, const UItemType* Type);
	
};
