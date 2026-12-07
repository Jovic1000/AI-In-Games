// Fill out your copyright notice in the Description page of Project Settings.
#pragma once
#include "CoreMinimal.h"
#include "AIController.h"
#include "NewAIController.generated.h"

class UPatrolRouteComponent;

UCLASS()
class AI_BEHAVIOR_TESTING_API ANewAIController : public AAIController
{
	GENERATED_BODY()

protected:

	virtual void OnPossess(APawn* InPawn) override;

	// Called by Unreal when a MoveTo request finishes (success or failure).
	virtual void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
		override;
	// Shortest and longest pause at each patrol point (seconds). Random in between.
	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float MinWaitTime = 1.5f;

	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float MaxWaitTime = 4.f;

	// Walking pace while patrolling (the template character runs at about 500).
	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float PatrolSpeed = 180.f;

	// How close counts as "arrived" (cm).
	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float AcceptanceRadius = 50.f;

private:

	void MoveToNextPoint();

	void ShowMessage(const FString& Text, const FColor& Color) const;

	UPROPERTY()
	TObjectPtr<UPatrolRouteComponent> Route;

	FTimerHandle PatrolTimer;
	int32 CurrentIndex = 0;
};
