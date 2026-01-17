

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Ydv_AnimInstanceBase.generated.h"

class UAbilitySystemComponent;

UCLASS()
class ANIMATIONSYSTEM_API UYdv_AnimInstanceBase : public UAnimInstance
{
	GENERATED_BODY()

public:

	UYdv_AnimInstanceBase(const FObjectInitializer& ObjectInitializer);
	

	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

protected:

	UPROPERTY(BlueprintReadOnly, Category = "Character State Data")
	float GroundDistance = -1.0f;

private:
	UFUNCTION(BlueprintCallable,BlueprintPure)
	float CalculateGroundDistance() const;
	
};

