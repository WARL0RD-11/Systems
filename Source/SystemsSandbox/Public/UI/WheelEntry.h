// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/ItemType.h"
#include "WheelEntry.generated.h"

/**
 * 
 */

USTRUCT(BlueprintType)
struct SYSTEMSSANDBOX_API FWheelEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	EItemCategory Category = EItemCategory::None;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<const UItemType> Type = nullptr;

	UPROPERTY(BlueprintReadOnly)
	int32 Count = 0;

	UPROPERTY(BlueprintReadOnly)
	FText DisplayName;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UTexture2D> Icon = nullptr;
};