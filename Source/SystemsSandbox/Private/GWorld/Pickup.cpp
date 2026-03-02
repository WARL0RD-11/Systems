// Fill out your copyright notice in the Description page of Project Settings.


#include "GWorld/Pickup.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Inventory/InventoryComponent.h"

// Sets default values
APickup::APickup()
{
	PrimaryActorTick.bCanEverTick = false;

	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere Collision"));
	SetRootComponent(Sphere);
	Sphere->InitSphereRadius(80.f);
	Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	Sphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);


	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Sphere);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

bool APickup::TryGiveTo(AActor* Receiver)
{
	if (!Receiver || !ItemType) return false;

	UInventoryComponent* InvComp = Receiver->FindComponentByClass<UInventoryComponent>();
	if (!InvComp) return false;

	const bool bAdded = InvComp->AddItem(ItemType.Get(), Count);
	if (bAdded)
	{
		Destroy();
		return true;
	}

	return false;
}


