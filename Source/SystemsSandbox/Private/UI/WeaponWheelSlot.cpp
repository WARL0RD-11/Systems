// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WeaponWheelSlot.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

void UWeaponWheelSlot::SetSlotData(UTexture2D* Icon, int32 Count, bool bHasItem)
{
	if (IMG_Icon)
	{
		IMG_Icon->SetVisibility(bHasItem ? ESlateVisibility::Visible : ESlateVisibility::Hidden);

		if (bHasItem && Icon)
		{
			IMG_Icon->SetBrushFromTexture(Icon);
		}
	}

	if(IMG_Empty)
	{
		IMG_Empty->SetVisibility(bHasItem ? ESlateVisibility::Hidden : ESlateVisibility::Visible);
	}

	if (TXT_Count)
	{
		const bool bShowCount = bHasItem && Count > 1;
		TXT_Count->SetVisibility(bShowCount ? ESlateVisibility::Visible : ESlateVisibility::Hidden);

		if (bShowCount)
		{
			TXT_Count->SetText(FText::AsNumber(Count));
		}
	}
}
