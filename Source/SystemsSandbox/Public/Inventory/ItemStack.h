// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemStack.generated.h"

/**
 * 
 */

class UItemType;

USTRUCT(BlueprintType)
struct SYSTEMSSANDBOX_API FItemStack 
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<const UItemType> Type = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Count = 0;


	bool IsValid() const { return Type != nullptr && Count > 0;  }

};
