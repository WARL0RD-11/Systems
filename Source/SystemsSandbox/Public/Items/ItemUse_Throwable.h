// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/ItemUseBehavior.h"
#include "ItemUse_Throwable.generated.h"

/**
 * 
 */
UCLASS()
class SYSTEMSSANDBOX_API UItemUse_Throwable : public UItemUseBehavior
{
	GENERATED_BODY()

public: 
	virtual bool Use_Implementation(AActor* User, UInventoryComponent* Inventory, const UItemType* Type) override;

	UPROPERTY(EditAnywhere, Category = "Throw")
	TSubclassOf<AActor> ProjectileClass;

	UPROPERTY(EditAnywhere, Category = "Throw")
	float SpawnForwardOffset = 100.f;
};
