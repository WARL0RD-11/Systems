// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WeaponWheelSlot.generated.h"

/**
 * 
 */

class UImage;
class UTextBlock;

UCLASS()
class SYSTEMSSANDBOX_API UWeaponWheelSlot : public UUserWidget
{
	GENERATED_BODY()
	

public:

    UFUNCTION(BlueprintCallable)
    void SetSlotData(UTexture2D* Icon, int32 Count, bool bHasItem);

protected:
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UImage> IMG_Icon;
    UPROPERTY(meta = (BindWidget)) TObjectPtr<UTextBlock> TXT_Count;
    UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> IMG_Empty;

};
