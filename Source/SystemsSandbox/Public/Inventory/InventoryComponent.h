// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ItemStack.h"
#include "Items/ItemType.h"
#include "InventoryComponent.generated.h"


class UItemType;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEquippedChanged, const UItemType*, NewEquipped);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SYSTEMSSANDBOX_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UInventoryComponent();
	//virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(BlueprintAssignable)
	FOnInventoryChanged OnInventoryChanged;

	UPROPERTY(BlueprintAssignable)
	FOnEquippedChanged OnEquippedChanged;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FItemStack> Stacks;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
    TObjectPtr<const UItemType> EquippedType = nullptr;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
    TObjectPtr<AActor> EquippedActor = nullptr;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory|Equip")
    FName EquipSocketName = TEXT("WeaponSocket");

    // Core API
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool AddItem(const UItemType* Type, int32 Count);

    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool RemoveItem(const UItemType* Type, int32 Count);

    // Behavior-driven use (Strategy)
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool UseItem(const UItemType* Type);

    // Equip is still a utility the Equip behavior uses
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool EquipItem(const UItemType* Type);

    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void Unequip();

    UFUNCTION(BlueprintCallable, Category = "Inventory")
    int32 GetCount(const UItemType* Type) const;

    UFUNCTION(BlueprintCallable, Category = "Inventory")
    const UItemType* FindFirstByCategory(EItemCategory Category) const;

private:
    int32 FindStackIndex(const UItemType* Type) const;
    int32 FindOrAddStack(const UItemType* Type);
    void Compact();

    bool SpawnAndAttachEquipActor(const UItemType* Type);
    void DestroyEquippedActor();

protected:
	//virtual void BeginPlay() override;

private:

		
};
