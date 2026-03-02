// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WeaponWheel.h"
#include "UI/WeaponWheelSlot.h"

#include "Inventory/InventoryComponent.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UWeaponWheel::NativeConstruct()
{
	Super::NativeConstruct();

	Categories =
	{
		EItemCategory::Pistol,
		EItemCategory::SMG,
		EItemCategory::Rifle,
		EItemCategory::Shotgun,
		EItemCategory::Heavy,
		EItemCategory::Melee,
		EItemCategory::Throwable,
		EItemCategory::Consumable
	};

	RebuildEntries();

	BuildSlotWidgets();
	RefreshSlotWidget();
	UpdateHighlightAndCenter();
}

void UWeaponWheel::NativeDestruct()
{
	if (Inventory)
	{
		Inventory->OnInventoryChanged.RemoveDynamic(this, &UWeaponWheel::HandleInventoryChanged);
	}

	Super::NativeDestruct();
}

void UWeaponWheel::SetInventory(UInventoryComponent* InInventory)
{
	if (Inventory)
	{
		Inventory->OnInventoryChanged.RemoveDynamic(this, &UWeaponWheel::HandleInventoryChanged);
	}

	Inventory = InInventory;

	if (Inventory)
	{
		Inventory->OnInventoryChanged.AddDynamic(this, &UWeaponWheel::HandleInventoryChanged);
	}

	RebuildEntries();
	BuildSlotWidgets();
	RefreshSlotWidget();
	UpdateHighlightAndCenter();
}

void UWeaponWheel::HandleInventoryChanged()
{
	RebuildEntries();
	BuildSlotWidgets();
	RefreshSlotWidget();
	UpdateHighlightAndCenter();
}

void UWeaponWheel::RebuildEntries()
{
	Entries.Empty();
	Entries.Reserve(Categories.Num());

	for (EItemCategory Cat : Categories)
	{
		FWheelEntry Entry;
		Entry.Category = Cat;

		if (Inventory)
		{
			const UItemType* Found = Inventory->FindFirstByCategory(Cat);

			if (Found)
			{
				Entry.Type = Found;
				Entry.Count = Inventory->GetCount(Found);
				Entry.Icon = Found->Icon;
				Entry.DisplayName = Found->DisplayName;
			}
		}
		Entries.Add(Entry);
	}

	BP_OnEntriesChanged();
}

void UWeaponWheel::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	UpdateSelectionFromMouse();
}

void UWeaponWheel::UpdateSelectionFromMouse()
{
	APlayerController* PC = GetOwningPlayer();
	if (!PC) return;

	float MouseX = 0.f, MouseY = 0.f;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;

	const FVector2D MousePos(MouseX, MouseY);

	const FGeometry& Geo = GetCachedGeometry();
	const FVector2D Center = Geo.GetAbsolutePosition() + (Geo.GetLocalSize() * 0.5f);

	FVector2D Delta = MousePos - Center;

	const float Deadzone = 40.f;
	if (Delta.SizeSquared() < Deadzone * Deadzone)
	{
		UpdateHighlightAndCenter();
		return;
	}

	float Angle = FMath::Atan2(Delta.Y, Delta.X);
	if (Angle < 0.f) Angle += 2.f * PI;

	const int32 SegmentCount = Categories.Num();
	const float SegmentSize = (2.f * PI) / SegmentCount;

	int32 NewIndex = FMath::FloorToInt(Angle / SegmentSize);
	NewIndex = FMath::Clamp(NewIndex, 0, SegmentCount - 1);

	if (NewIndex != SelectedIndex)
	{
		SelectedIndex = NewIndex;
		BP_OnSelectionChanged(SelectedIndex);
		UpdateHighlightAndCenter();
	}
}

const UItemType* UWeaponWheel::GetSelectedType() const
{
	if (!Entries.IsValidIndex(SelectedIndex)) return nullptr;

	return Entries[SelectedIndex].Type.Get();
}

void UWeaponWheel::BuildSlotWidgets()
{
	if (!SlotsCanvas || !SlotWidgetClass) return;
	if (SlotWidgets.Num() == Categories.Num()) return;

	SlotsCanvas->ClearChildren();
	SlotWidgets.Empty();
	SlotWidgets.Reserve(Categories.Num());

	const int32 Num = Categories.Num();

	for (int32 i = 0; i < Num; i++)
	{
		UWeaponWheelSlot* m_Slot = CreateWidget<UWeaponWheelSlot>(GetOwningPlayer(), SlotWidgetClass);
		if (!m_Slot) return;

		SlotWidgets.Add(m_Slot);

		UCanvasPanelSlot* CPS = SlotsCanvas->AddChildToCanvas(m_Slot);
		if (!CPS) return;

		CPS->SetAnchors(FAnchors(0.5f, 0.5f));
		CPS->SetAlignment(FVector2D(0.5f, 0.5f));
		CPS->SetAutoSize(true);

		//CIRCLE ARRANGEMENT MATHS :)
		const float AngleDeg = (360.f / Num) * i ;
		const float AngleRad = FMath::DegreesToRadians(AngleDeg);

		const float X = FMath::Cos(AngleRad) * Radius;
		const float Y = FMath::Sin(AngleRad) * Radius;

		CPS->SetPosition(FVector2D(X, Y));
	}
}

void UWeaponWheel::RefreshSlotWidget()
{
	const int32 Num = FMath::Min(SlotWidgets.Num(), Entries.Num());
	for (int32 i = 0; i < Num; i++)
	{
		UWeaponWheelSlot* m_Slot = SlotWidgets[i];
		const FWheelEntry& E = Entries[i];

		const bool bHasItem = (E.Type != nullptr);
		m_Slot->SetSlotData(E.Icon, E.Count, bHasItem);
	}
}

void UWeaponWheel::UpdateHighlightAndCenter()
{
	if (!Entries.IsValidIndex(SelectedIndex)) return;

	if (TXT_CenterName)
	{
		const FText Name = Entries[SelectedIndex].Type ? Entries[SelectedIndex].DisplayName : FText::FromString(TEXT("Empty"));
		TXT_CenterName->SetText(Name);
	}

	if (TXT_CenterCount)
	{
		const int32 Count = Entries[SelectedIndex].Count;
		TXT_CenterCount->SetText((Count>=1) ? FText::FromString(FString::Printf(TEXT("x%d"), Count)) : FText::GetEmpty());
	}

	if (IMG_Highlight && SlotWidgets.IsValidIndex(SelectedIndex))
	{
		UCanvasPanelSlot* SlotCPS = Cast<UCanvasPanelSlot>(SlotWidgets[SelectedIndex]->Slot);
		UCanvasPanelSlot* HighlightCPS = Cast<UCanvasPanelSlot>(IMG_Highlight->Slot);

		if (SlotCPS && HighlightCPS)
		{
			HighlightCPS->SetAnchors(FAnchors(0.5f, 0.5f));
			HighlightCPS->SetAlignment(FVector2D(0.5f, 0.5f));
			HighlightCPS->SetPosition(SlotCPS->GetPosition());
		}
	}
}