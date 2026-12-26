// Christopher Davis All Rights reserved

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_OrientToTargetActor.generated.h"

UCLASS()
class WARRIOR_API UBTService_OrientToTargetActor : public UBTService
{
    GENERATED_BODY()

    //~ Begin UBTNode Interface
    virtual void InitializeFromAsset(UBehaviorTree& Asset) override;
    virtual FString GetStaticDescription() const override;
    //~ End UBTNode Interface

    //~ Begin UBTTaskNode Interface
    virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
    //~ End UBTTaskNode Interface

    UBTService_OrientToTargetActor();

    UPROPERTY(EditAnywhere, Category = "Target")
    FBlackboardKeySelector InTargetActorKey;

    UPROPERTY(EditAnywhere, Category = "Target")
    float RotationInterpSpeed;
};