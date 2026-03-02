// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/ItemUse_Throwable.h"

#include "Inventory/InventoryComponent.h"

bool UItemUse_Throwable::Use_Implementation(AActor* User, UInventoryComponent* Inventory, const UItemType* Type)
{
	if (!User || !Inventory || !Type) return false;

	if (!ProjectileClass) return false;

	if (!Inventory->RemoveItem(Type, 1))
		return false;

	UWorld* World = User->GetWorld();
	if (!World) return false;

	const FVector Forward = User->GetActorForwardVector();
	const FVector SpawnLocation = User->GetActorLocation() + Forward * SpawnForwardOffset + FVector(0, 0, 50.f);
	const FRotator SpawnRotation = Forward.Rotation();

	FActorSpawnParameters Params;
	Params.Owner = User;
	Params.Instigator = Cast<APawn>(User);

	World->SpawnActor<AActor>(ProjectileClass, SpawnLocation, SpawnRotation, Params);

	return true;

}
