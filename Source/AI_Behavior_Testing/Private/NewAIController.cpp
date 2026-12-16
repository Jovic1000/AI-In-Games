// AgentAIController.cpp
// GAP5505 AI for Games - Week 1 Session 2 (version 3)
#include "NewAIController.h"
#include "GridPathfinder.h"
#include "PatrolRouteComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"
ANewAIController::ANewAIController() 
{
	PrimaryActorTick.bCanEverTick = true;
}
void ANewAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	Route = InPawn->FindComponentByClass<UPatrolRouteComponent>();
	if (!Route || Route->PatrolPoints.Num() == 0)
	{
		ShowMessage(FString::Printf(TEXT("%s has no patrol points"), *InPawn->GetName()), FColor::
			Red);
		return;
	}
	if (ACharacter* MyCharacter = GetCharacter())
	{
		MyCharacter->GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
	}
	// Start a moment later: the level (and the grid) must be ready first
	GetWorldTimerManager().SetTimer(PatrolTimer, this, &ANewAIController::MoveToNextPoint, 0.5f,
		false);
}
void ANewAIController::MoveToNextPoint()
{
	// Find the grid in the level the first time we need it
	if (!Grid)
	{
		TActorIterator<AGridPathfinder> It(GetWorld());
		Grid = It ? *It : nullptr;
		if (!Grid)
		{
			ShowMessage(TEXT("No GridPathfinder in the level"), FColor::Red);
			return;
		}
	}
	AActor* Target = Route->PatrolPoints[CurrentIndex].Get();
	if (!Target || !GetPawn())
	{
		return;
	}
	// Ask YOUR A* for a path
	Path = Grid->FindPath(GetPawn()->GetActorLocation(), Target->GetActorLocation());
	if (Path.Num() == 0)
	{
		ShowMessage(FString::Printf(TEXT("No path to %s: skipping it"), *Target->GetName()), FColor
			::Orange);
		CurrentIndex = (CurrentIndex + 1) % Route->PatrolPoints.Num();
		GetWorldTimerManager().SetTimer(PatrolTimer, this, &ANewAIController::MoveToNextPoint, 1.f, false);
		return;
	}
	// Path[0] is the cell we are standing in, so head for the next one
	PathIndex = Path.Num() > 1 ? 1 : 0;
	bFollowingPath = true;
}
void ANewAIController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	APawn* MyPawn = GetPawn();
	if (!bFollowingPath || !MyPawn)
	{
		return;
	}
	// Direction to the current waypoint (ignore height)
	FVector ToWaypoint = Path[PathIndex] - MyPawn->GetActorLocation();
	ToWaypoint.Z = 0.f;
	if (ToWaypoint.Size() < WaypointRadius)
	{
		++PathIndex; // reached it: next waypoint
		if (PathIndex >= Path.Num())
		{
			bFollowingPath = false;
			ArrivedAtPatrolPoint();
			return;
		}
	}
	else
	{
		// Walk towards it. The CharacterMovementComponent does the actual moving.
		MyPawn->AddMovementInput(ToWaypoint.GetSafeNormal());
	}
	if (bDrawPath)
	{
		for (int32 i = PathIndex; i + 1 < Path.Num(); ++i)
		{
			DrawDebugLine(GetWorld(), Path[i] + FVector(0, 0, 20.f), Path[i + 1] + FVector(0, 0, 20.f), FColor::Cyan, false, -1.f, 0, 4.f);
		}
		DrawDebugSphere(GetWorld(), Path[PathIndex] + FVector(0, 0, 20.f), 15.f, 8, FColor::Yellow,
			false, -1.f);
	}
}
void ANewAIController::ArrivedAtPatrolPoint()
{
	CurrentIndex = (CurrentIndex + 1) % Route->PatrolPoints.Num();
	const float Wait = FMath::FRandRange(MinWaitTime, MaxWaitTime);
	GetWorldTimerManager().SetTimer(PatrolTimer, this, &ANewAIController::MoveToNextPoint, Wait,
		false);
}
void ANewAIController::ShowMessage(const FString& Text, const FColor& Color) const
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, Color, Text);
	}
	UE_LOG(LogTemp, Warning, TEXT("%s"), *Text);
}

