// AgentAIController.cpp
// GAP5505 AI for Games - Week 1 Session 1 solution
#include "NewAIController.h"
#include "PatrolRouteComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "TimerManager.h"


void ANewAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// The patrol route lives on the BODY, so each placed enemy can have its own.
	Route = InPawn->FindComponentByClass<UPatrolRouteComponent>();
	if (!Route || Route->PatrolPoints.Num() == 0)
	{
		ShowMessage(FString::Printf(TEXT("%s has no patrol points"), *InPawn->GetName()), FColor::Red);
		return;
	}

	// Walk, don't run.
	if (ACharacter* MyCharacter = GetCharacter())
	{
		MyCharacter->GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
	}


	// Wait half a second so the level and navigation are ready
	GetWorldTimerManager().SetTimer(PatrolTimer, this, &ANewAIController::MoveToNextPoint, 0.5f, false);
}

void ANewAIController::MoveToNextPoint()
{
	// Null Check For Target
	AActor* Target = Route ? Route->PatrolPoints[CurrentIndex].Get() : nullptr;
	if (!Target)
	{
		return;
	}

	DrawDebugSphere(GetWorld(), Target->GetActorLocation(), 40.f, 12, FColor::Yellow, false, 3.f);
	const EPathFollowingRequestResult::Type Result = MoveToLocation(Target->GetActorLocation(), AcceptanceRadius);

	if (Result == EPathFollowingRequestResult::Failed)
	{
		ShowMessage(TEXT("Move failed: is the patrol point on the NavMesh (green area)?"), FColor::
			Red);
	}
}

void ANewAIController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result
)
{
	Super::OnMoveCompleted(RequestID, Result);
	if (!Route || Route->PatrolPoints.Num() == 0)
	{
		return;
	}
	if (Result.IsSuccess())
	{
		// Next point; % wraps back to 0 at the end so the route loops.
		CurrentIndex = (CurrentIndex + 1) % Route->PatrolPoints.Num();

		// A random pause looks less robotic.
		const float Wait = FMath::FRandRange(MinWaitTime, MaxWaitTime);
		GetWorldTimerManager().SetTimer(PatrolTimer, this, &ANewAIController::MoveToNextPoint,
			Wait, false);
	}
	else
	{
		// Could not get there: try again in a second.
		GetWorldTimerManager().SetTimer(PatrolTimer, this, &ANewAIController::MoveToNextPoint, 1.f, false);
	}
}

void ANewAIController::ShowMessage(const FString& Text, const FColor& Color) const
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, Color, Text);
	}
	UE_LOG(LogTemp, Warning, TEXT("%s"), *Text);
}