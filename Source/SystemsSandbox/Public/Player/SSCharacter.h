// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Items/ItemType.h"
#include "SSCharacter.generated.h"

class UInventoryComponent;
class UHealthComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

UCLASS()
class SYSTEMSSANDBOX_API ASSCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ASSCharacter();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	virtual void BeginPlay() override;

private:	

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<UInventoryComponent> Inventory;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<UHealthComponent> Health;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> IMC_Player;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> IA_Move;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> IA_Look;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> IA_Jump;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> IA_Interact;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> IA_UseEquipped;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> IA_QuickEquipPistol;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> IA_QuickEquipRifle;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> IA_QuickUseConsumable;

    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void StartJump();
    void StopJump();

    void Interact(const FInputActionValue& Value);
    void UseEquipped(const FInputActionValue& Value);

    void QuickEquipPistol(const FInputActionValue& Value);
    void QuickEquipRifle(const FInputActionValue& Value);
    void QuickUseConsumable(const FInputActionValue& Value);
    void QuickEquipCategory(EItemCategory Category);
    void QuickUseCategory(EItemCategory Category);

    UFUNCTION()
    void HandleInventoryChanged();

    UFUNCTION()
    void HandleEquippedChanged(const UItemType* NewEquipped);

    UFUNCTION()
    void HandleHealthChanged(float NewHealth, float MaxHealth);


    //UI BINDING 

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<class UWeaponWheel> WeaponWheelClass;

    UPROPERTY()
    TObjectPtr<class UWeaponWheel> WeaponWheelWidget;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> IA_WheelHold;

    void WheelHoldStarted(const FInputActionValue& Value);
    void WheelHoldCompleted(const FInputActionValue& Value);

    void OpenWheel();
    void CloseWheel(bool bShouldClose);

    UPROPERTY()
    bool bWheelOpen = false;
};
