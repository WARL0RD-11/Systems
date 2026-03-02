#include "Inventory/InventoryComponent.h"
#include "Items/ItemUseBehavior.h"
#include "GameFramework/Character.h"
#include "Components/SkeletalMeshComponent.h"

UInventoryComponent::UInventoryComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

int32 UInventoryComponent::FindStackIndex(const UItemType* Type) const
{
    if (!Type) return INDEX_NONE;
    for (int32 i = 0; i < Stacks.Num(); ++i)
    {
        if (Stacks[i].Type == Type && Stacks[i].Count > 0)
            return i;
    }
    return INDEX_NONE;
}

int32 UInventoryComponent::FindOrAddStack(const UItemType* Type)
{
    int32 Existing = FindStackIndex(Type);
    if (Existing != INDEX_NONE) return Existing;

    FItemStack NewStack;
    NewStack.Type = Type;
    NewStack.Count = 0;
    return Stacks.Add(NewStack);
}

bool UInventoryComponent::AddItem(const UItemType* Type, int32 Count)
{
    if (!Type || Count <= 0) return false;

    const int32 Idx = FindOrAddStack(Type);
    FItemStack& Stack = Stacks[Idx];

    const int32 MaxStack = FMath::Max(1, Type->MaxStackSize);

    if (MaxStack == 1 && Stack.Count > 0)
        return false;

    Stack.Count = FMath::Clamp(Stack.Count + Count, 0, MaxStack);

    OnInventoryChanged.Broadcast();
    return true;
}

bool UInventoryComponent::RemoveItem(const UItemType* Type, int32 Count)
{
    if (!Type || Count <= 0) return false;

    const int32 Idx = FindStackIndex(Type);
    if (Idx == INDEX_NONE) return false;

    FItemStack& Stack = Stacks[Idx];
    if (Stack.Count < Count) return false;

    Stack.Count -= Count;
    Compact();
    OnInventoryChanged.Broadcast();
    return true;
}

int32 UInventoryComponent::GetCount(const UItemType* Type) const
{
    const int32 Idx = FindStackIndex(Type);
    return (Idx != INDEX_NONE) ? Stacks[Idx].Count : 0;
}

const UItemType* UInventoryComponent::FindFirstByCategory(EItemCategory Category) const
{
    for (const FItemStack& S : Stacks)
    {
        if (S.IsValid() && S.Type->Category == Category)
            return S.Type.Get();
    }
    return nullptr;
}

bool UInventoryComponent::UseItem(const UItemType* Type)
{
    if (!Type || GetCount(Type) <= 0) return false;

    bool bUsed = false;

    if (Type->UseBehavior)
    {
        AActor* UserActor = GetOwner();
        return Type->UseBehavior->Use(UserActor, this, Type);
    }

    if (!bUsed) return false;

    if(EquippedType == Type)
    {
        if (GetCount(Type) > 0)
        {
            SpawnAndAttachEquipActor(Type);
            OnEquippedChanged.Broadcast(EquippedType);
        }
        else
        {
            Unequip();
        }
    }

    return true;
}

bool UInventoryComponent::EquipItem(const UItemType* Type)
{
    if (!Type || GetCount(Type) <= 0) return false;

    if (EquippedType == Type && EquippedActor)
        return true;

    EquippedType = Type;

    if (!SpawnAndAttachEquipActor(Type))
    {
        EquippedType = nullptr;
        return false;
    }

    OnEquippedChanged.Broadcast(EquippedType);
    return true;
}

void UInventoryComponent::Unequip()
{
    EquippedType = nullptr;
    DestroyEquippedActor();
    OnEquippedChanged.Broadcast(nullptr);
}

void UInventoryComponent::Compact()
{
    if (EquippedType && GetCount(EquippedType) <= 0)
        Unequip();

    for (int32 i = Stacks.Num() - 1; i >= 0; --i)
    {
        if (!Stacks[i].IsValid())
            Stacks.RemoveAt(i);
    }
}

bool UInventoryComponent::SpawnAndAttachEquipActor(const UItemType* Type)
{
    DestroyEquippedActor();

    if (!Type || !Type->EquipActorClass) return false;

    ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
    if (!OwnerChar) return false;

    USkeletalMeshComponent* Mesh = OwnerChar->GetMesh();
    if (!Mesh) return false;

    UWorld* World = GetWorld();
    if (!World) return false;

    FActorSpawnParameters Params;
    Params.Owner = OwnerChar;
    Params.Instigator = OwnerChar;

    EquippedActor = World->SpawnActor<AActor>(Type->EquipActorClass, Params);
    if (!EquippedActor) return false;

    EquippedActor->AttachToComponent(
        Mesh,
        FAttachmentTransformRules::SnapToTargetNotIncludingScale,
        EquipSocketName
    );

    return true;
}

void UInventoryComponent::DestroyEquippedActor()
{
    if (EquippedActor)
    {
        EquippedActor->Destroy();
        EquippedActor = nullptr;
    }
}