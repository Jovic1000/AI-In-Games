// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PatrolRouteComponent.generated.h"


// BlueprintSpawnableComponent = appears in the "Add Component" list in Blueprints.
UCLASS(ClassGroup=(AI), meta = (BlueprintSpawnableComponent))
class AI_BEHAVIOR_TESTING_API UPatrolRouteComponent : public UActorComponent
{

	GENERATED_BODY()

public:
	// EditInstanceOnly = set on each enemy placed in the level (each can have its own route).
	// Pick Target Point actors from the level, in the order they should be visited.
	UPatrolRouteComponent();

	UPROPERTY(EditInstanceOnly, Category = "Patrol")
	TArray<TObjectPtr<AActor>> PatrolPoints;

};
