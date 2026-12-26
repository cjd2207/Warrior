
// Christopher Davis All Rights reserved

#include "AI/BTService_OrientToTargetActor.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "GameFramework/Pawn.h"

UBTService_OrientToTargetActor::UBTService_OrientToTargetActor()
{
    NodeName = TEXT("Native Orient Rotation To Target Actor");

    INIT_SERVICE_NODE_NOTIFY_FLAGS();

    RotationInterpSpeed = 5.f;
    Interval = 0.1f;
    RandomDeviation = 0.f;

    InTargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, InTargetActorKey), AActor::StaticClass());
}

FString UBTService_OrientToTargetActor::GetStaticDescription() const
{
    const FString KeyDescription = InTargetActorKey.SelectedKeyName.ToString();

    return FString::Printf(TEXT("Orient rotation to %s Key %s"), *KeyDescription, *GetStaticServiceDescription());
}

void UBTService_OrientToTargetActor::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
    AAIController* AIController = OwnerComp.GetAIOwner();

    if (!Blackboard || !AIController)
    {
        return;
    }

    AActor* TargetActor = Cast<AActor>(Blackboard->GetValueAsObject(InTargetActorKey.SelectedKeyName));

    APawn* OwningPawn = AIController->GetPawn();

    if (!OwningPawn || !TargetActor)
    {
        return;
    }

    // Calculate direction towards target.
    FVector Direction = TargetActor->GetActorLocation() - OwningPawn->GetActorLocation();

    // Only rotate horizontally.
    Direction.Z = 0.f;

    if (Direction.IsNearlyZero())
    {
        return;
    }

    // Calculate desired rotation.
    const FRotator LookRot = Direction.Rotation();

    // Smoothly interpolate rotation.
    const FRotator TargetRot = FMath::RInterpTo(OwningPawn->GetActorRotation(), LookRot, DeltaSeconds, RotationInterpSpeed);

    // Apply rotation.
    OwningPawn->SetActorRotation(TargetRot);
}

void UBTService_OrientToTargetActor::InitializeFromAsset(UBehaviorTree& Asset)
{
    Super::InitializeFromAsset(Asset);

    if (UBlackboardData* BBAsset = GetBlackboardAsset())
    {
        InTargetActorKey.ResolveSelectedKey(*BBAsset);
    }
}
