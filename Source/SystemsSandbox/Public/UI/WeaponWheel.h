// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Items/ItemType.h"
#include "UI/WheelEntry.h"
#include "WeaponWheel.generated.h"

/**
 * 
 */

class UInventoryComponent;
class UCanvasPanel;
class UImage;
class UTextBlock;
class UWeaponWheelSlot;

UCLASS(Blueprintable, BlueprintType)
class SYSTEMSSANDBOX_API UWeaponWheel : public UUserWidget
{
	GENERATED_BODY()

public:
	
	UFUNCTION(BlueprintCallable)
	void SetInventory(UInventoryComponent* InInventory);

	UFUNCTION(BlueprintCallable)
	const UItemType* GetSelectedType() const;

	UFUNCTION(BlueprintCallable)
	int32 GetSelectedIndex() const { return SelectedIndex; }

	UFUNCTION(BlueprintCallable)
	const TArray<FWheelEntry>& GetEntries() const { return Entries; }

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UFUNCTION(BlueprintImplementableEvent)
	void BP_OnEntriesChanged();

	UFUNCTION(BlueprintImplementableEvent)
	void BP_OnSelectionChanged(int32 NewIndex);



	//-----------------------UI FIELDS-----------------------
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UCanvasPanel> SlotsCanvas;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> IMG_Highlight;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UTextBlock> TXT_CenterName;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UTextBlock> TXT_CenterCount;

	UPROPERTY(EditDefaultsOnly, Category = "Wheel")
	TSubclassOf<UWeaponWheelSlot> SlotWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Wheel")
	float Radius = 260.f;

	UPROPERTY(EditDefaultsOnly, Category = "Wheel")
	float DeadZone = 40.f;

private:
	UPROPERTY()
	TObjectPtr<UInventoryComponent> Inventory;

	UPROPERTY()
	TArray<EItemCategory> Categories;

	UPROPERTY()
	TArray<FWheelEntry> Entries;

	int32 SelectedIndex = 0;

	void RebuildEntries();
	void UpdateSelectionFromMouse();

	UFUNCTION()
	void HandleInventoryChanged();


	//-----------------------UI FIELDS-----------------------

	UPROPERTY() 
	TArray<TObjectPtr<UWeaponWheelSlot>> SlotWidgets;

	void BuildSlotWidgets();
	void RefreshSlotWidget();
	void UpdateHighlightAndCenter();

};
