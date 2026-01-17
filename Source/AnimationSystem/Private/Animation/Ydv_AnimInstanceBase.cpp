// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/Ydv_AnimInstanceBase.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"

#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif


UYdv_AnimInstanceBase::UYdv_AnimInstanceBase(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer)
{
	
}

void UYdv_AnimInstanceBase::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	
}

void UYdv_AnimInstanceBase::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	GroundDistance = CalculateGroundDistance();
	
}

float UYdv_AnimInstanceBase::CalculateGroundDistance() const
{
	const ACharacter* Character = Cast<ACharacter>(GetOwningActor());
	if (!Character)
	{
		return 0.f;
	}

	const UCapsuleComponent* CapsuleComp = Character->GetCapsuleComponent();
	if (!CapsuleComp)
	{
		return 0.f;
	}

	float TraceLength = 500.f;
	float CapsuleHalfHeight = CapsuleComp->GetScaledCapsuleHalfHeight();
	//trace line from capsule base to ground
	FHitResult HitResult;
	FVector Start = CapsuleComp->GetComponentLocation() - FVector(0.f, 0.f, CapsuleHalfHeight);
	FVector End = Start - FVector(0.f, 0.f, CapsuleHalfHeight + TraceLength); //trace down an additional 500 units
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Character);
	if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, QueryParams))
	{
		return HitResult.Distance;
	}
	else
	{
		return TraceLength; //no ground found within trace distance
	}
}



