// AgentAIController.h
// GAP5505 AI for Games - Week 1 Session 2 (version 3)
// The agent's BRAIN. It now patrols using YOUR A* path on the grid, not Unreal's NavMesh.
#pragma once
#include "CoreMinimal.h"
#include "AIController.h"
#include "NewAIController.generated.h"
class UPatrolRouteComponent;
class AGridPathfinder;

UCLASS()
class ANewAIController : public AAIController
{
	GENERATED_BODY()
public:
	ANewAIController();
	virtual void Tick(float DeltaSeconds) override;
protected:
	virtual void OnPossess(APawn* InPawn) override;
	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float MinWaitTime = 1.5f;
	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float MaxWaitTime = 4.f;
	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float PatrolSpeed = 180.f;
	// How close (cm) counts as reaching a waypoint on the path
	UPROPERTY(EditAnywhere, Category = "AI|Path")
	float WaypointRadius = 40.f;
	UPROPERTY(EditAnywhere, Category = "AI|Path")
	bool bDrawPath = true;
private:
	void MoveToNextPoint();
	void ArrivedAtPatrolPoint();
	void ShowMessage(const FString& Text, const FColor& Color) const;
	UPROPERTY()
	TObjectPtr<UPatrolRouteComponent> Route;
	UPROPERTY()
	TObjectPtr<AGridPathfinder> Grid;
	TArray<FVector> Path; // the A* path we are following
	int32 PathIndex = 0; // which waypoint we are walking to
	bool bFollowingPath = false;
	FTimerHandle PatrolTimer;
	int32 CurrentIndex = 0; // which patrol point is next
};