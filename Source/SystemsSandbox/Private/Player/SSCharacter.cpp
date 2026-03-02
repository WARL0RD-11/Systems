// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/SSCharacter.h"
#include "Inventory/InventoryComponent.h"
#include "Player/HealthComponent.h"
#include "GWorld/Pickup.h"

#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"

#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

#include "UI/WeaponWheel.h"
#include "Blueprint/UserWidget.h"

ASSCharacter::ASSCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	Inventory = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory Comp"));
	Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health Comp"));

}

void ASSCharacter::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	ULocalPlayer* LP = PC->GetLocalPlayer();
	if (!LP) return;

	UEnhancedInputLocalPlayerSubsystem* Subsystem = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!Subsystem || !IMC_Player) return;

	Subsystem->ClearAllMappings();
	Subsystem->AddMappingContext(IMC_Player, 0);

	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Orange, FString::Printf(TEXT("Controller: %s"), *PC->GetName()));

	if (!Inventory || !Health) return;
	
	Inventory->OnInventoryChanged.AddDynamic(this, &ASSCharacter::HandleInventoryChanged);
	Inventory->OnEquippedChanged.AddDynamic(this, &ASSCharacter::HandleEquippedChanged);
	Health->OnHealthChanged.AddDynamic(this, &ASSCharacter::HandleHealthChanged);
}

void ASSCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASSCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EIC) return;

	EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &ASSCharacter::Move);
	EIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &ASSCharacter::Look);
	EIC->BindAction(IA_Jump, ETriggerEvent::Started, this, &ASSCharacter::StartJump);
	EIC->BindAction(IA_Jump, ETriggerEvent::Completed, this, &ASSCharacter::StopJump);

	EIC->BindAction(IA_Interact, ETriggerEvent::Started, this, &ASSCharacter::Interact);
	EIC->BindAction(IA_UseEquipped, ETriggerEvent::Started, this, &ASSCharacter::UseEquipped);

	EIC->BindAction(IA_QuickEquipPistol, ETriggerEvent::Started, this, &ASSCharacter::QuickEquipPistol);
	EIC->BindAction(IA_QuickEquipRifle, ETriggerEvent::Started, this, &ASSCharacter::QuickEquipRifle);
	EIC->BindAction(IA_QuickUseConsumable, ETriggerEvent::Started, this, &ASSCharacter::QuickUseConsumable);

	EIC->BindAction(IA_WheelHold, ETriggerEvent::Started, this, &ASSCharacter::WheelHoldStarted);
	EIC->BindAction(IA_WheelHold, ETriggerEvent::Completed, this, &ASSCharacter::WheelHoldCompleted);

}

void ASSCharacter::Move(const FInputActionValue& Value)
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	FVector2D MovementVector = Value.Get<FVector2D>();

	const FRotator Rotation = PC->GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y); 
	AddMovementInput(ForwardDirection, MovementVector.Y);
	AddMovementInput(RightDirection, MovementVector.X);
}

void ASSCharacter::Look(const FInputActionValue& Value)
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	FVector2D LookAxisVector = Value.Get<FVector2D>();

	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(LookAxisVector.Y);
}

void ASSCharacter::StartJump()
{
	Jump();
}

void ASSCharacter::StopJump()
{
	StopJumping();
}

void ASSCharacter::Interact(const FInputActionValue& Value)
{
	TArray<AActor*> OverlappingActors;
	GetOverlappingActors(OverlappingActors, APickup::StaticClass());

	APickup* BestPickup = nullptr;
	float BestDistaceSq = FLT_MAX;

	for (auto* Actor : OverlappingActors)
	{
		APickup* Current = Cast<APickup>(Actor);
		if (!Current) return;

		const float Distance = FVector::DistSquared(Current->GetActorLocation(), GetActorLocation());
		if (Distance < BestDistaceSq)
		{
			BestDistaceSq = Distance;
			BestPickup = Current;
		}
	}

	if (BestPickup)
	{
		BestPickup->TryGiveTo(this);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red, TEXT("Nothing to pick up."));
	}
}

void ASSCharacter::UseEquipped(const FInputActionValue& Value)
{
	if (!Inventory) return;

	if (bWheelOpen) return;

	const UItemType* EquippedItem = Inventory->EquippedType.Get();
	if (!EquippedItem)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red, TEXT("No ITEM Equipped."));
		return;
	}

	Inventory->UseItem(EquippedItem);
}

void ASSCharacter::QuickEquipCategory(EItemCategory Category)
{
	if (!Inventory) return;

	const UItemType* Type = Inventory->FindFirstByCategory(Category);
	if (!Type)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Orange, TEXT("No item in category."));
		return;
	}
	Inventory->EquipItem(Type);
}

void ASSCharacter::QuickUseCategory(EItemCategory Category)
{
	if (!Inventory) return;

	const UItemType* Type = Inventory->FindFirstByCategory(Category);
	if (!Type)
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Orange, TEXT("No item in category."));
		return;
	}

	Inventory->UseItem(Type);
}

void ASSCharacter::QuickEquipPistol(const FInputActionValue& Value)
{
	QuickEquipCategory(EItemCategory::Pistol);
}

void ASSCharacter::QuickEquipRifle(const FInputActionValue& Value)
{
	QuickEquipCategory(EItemCategory::Rifle);
}

void ASSCharacter::QuickUseConsumable(const FInputActionValue& Value)
{
	QuickUseCategory(EItemCategory::Consumable);
}

void ASSCharacter::HandleInventoryChanged()
{
	if (!Inventory) return;

	FString Source = TEXT("Inventory: \n");
	for (const FItemStack& ItemStack : Inventory->Stacks)
	{
		if (!ItemStack.IsValid()) continue;
		Source += FString::Printf(TEXT("-%s x%d\n"), *ItemStack.Type->DisplayName.ToString(), ItemStack.Count);
	}
	GEngine->AddOnScreenDebugMessage(1001, 2.0f, FColor::Red, Source);
}

void ASSCharacter::HandleEquippedChanged(const UItemType* NewEquipped)
{
	const FString Name = NewEquipped ? NewEquipped->DisplayName.ToString() : TEXT("None");
	GEngine->AddOnScreenDebugMessage(1002, 2.0f, FColor::Green, FString::Printf(TEXT("Equipped: %s"), *Name));
}

void ASSCharacter::HandleHealthChanged(float NewHealth, float MaxHealth)
{
	GEngine->AddOnScreenDebugMessage(1003, 1.5f, FColor::Cyan,
		FString::Printf(TEXT("Health: %.0f / %.0f"), NewHealth, MaxHealth));
}


void ASSCharacter::WheelHoldStarted(const FInputActionValue& Value)
{
	OpenWheel();
}

void ASSCharacter::WheelHoldCompleted(const FInputActionValue& Value)
{
	CloseWheel(true);
}

void ASSCharacter::OpenWheel()
{
	bWheelOpen = true;

	if (WeaponWheelWidget) return;
	if (!WeaponWheelClass) return;

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	WeaponWheelWidget = CreateWidget<UWeaponWheel>(PC, WeaponWheelClass);
	if (!WeaponWheelWidget) return;

	WeaponWheelWidget->AddToViewport(50);
	WeaponWheelWidget->SetInventory(Inventory);

	PC->bShowMouseCursor = true;

	FInputModeGameAndUI Mode;
	Mode.SetWidgetToFocus(WeaponWheelWidget->TakeWidget());
	Mode.SetHideCursorDuringCapture(false);
	Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	PC->SetInputMode(Mode);

	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.2f);
}

void ASSCharacter::CloseWheel(bool bShouldClose)
{
	bWheelOpen = false;

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	if (!WeaponWheelWidget) return;

	if (bShouldClose && Inventory)
	{
		const UItemType* SelectedItem = WeaponWheelWidget->GetSelectedType();
		if (SelectedItem)
		{
			Inventory->EquipItem(SelectedItem);
		}
	}

	WeaponWheelWidget->RemoveFromParent();
	WeaponWheelWidget = nullptr;

	PC->bShowMouseCursor = false;
	PC->SetInputMode(FInputModeGameOnly());

	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
}