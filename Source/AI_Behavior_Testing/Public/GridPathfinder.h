// GridPathfinder.h
// GAP5505 AI for Games - Week 1 Session 2
// A simple spatial representation (a grid) plus A* pathfinding, drawn live in the editor.
// Place ONE in your level, on the floor, with rotation 0.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridPathfinder.generated.h"

UCLASS()
class AGridPathfinder : public AActor
{
    GENERATED_BODY()

public:
    AGridPathfinder();

    virtual void OnConstruction(const FTransform& Transform) override;

    // ---------- The grid (spatial representation) ----------
    UPROPERTY(EditAnywhere, Category = "Grid", meta = (ClampMin = "2"))
    int32 GridWidth = 30;

    UPROPERTY(EditAnywhere, Category = "Grid", meta = (ClampMin = "2"))
    int32 GridHeight = 30;

    UPROPERTY(EditAnywhere, Category = "Grid", meta = (ClampMin = "10"))
    float CellSize = 100.f;

    // Anything taller than this above the floor blocks a cell
    UPROPERTY(EditAnywhere, Category = "Grid")
    float ObstacleCheckHeight = 100.f;

    // ---------- Pathfinding settings ----------
    UPROPERTY(EditAnywhere, Category = "Pathfinding")
    bool bAllowDiagonal = false;

    // 0 = Dijkstra, 1 = A*, more than 1 = greedy (faster, not always shortest)
    UPROPERTY(EditAnywhere, Category = "Pathfinding", meta = (ClampMin = "0.0"))
    float HeuristicWeight = 1.f;

    // ---------- Editor preview ----------
    // Drag the diamond handles in the viewport to test paths in the editor
    UPROPERTY(EditAnywhere, Category = "Preview", meta = (MakeEditWidget = true))
    FVector PreviewStart = FVector(-1000.f, -1000.f, 0.f);

    UPROPERTY(EditAnywhere, Category = "Preview", meta = (MakeEditWidget = true))
    FVector PreviewGoal = FVector(1000.f, 1000.f, 0.f);

    UPROPERTY(EditAnywhere, Category = "Preview")
    bool bShowGrid = true;

    UPROPERTY(EditAnywhere, Category = "Preview")
    bool bShowExplored = true;

    // A button in the Details panel: rebuild the grid and redraw the preview path
    UFUNCTION(CallInEditor, Category = "Preview")
    void Recalculate();

    // Find a path between two world positions. Returns world points; empty = no path.
    UFUNCTION(BlueprintCallable, Category = "Pathfinding")
    TArray<FVector> FindPath(const FVector& WorldStart, const FVector& WorldGoal);

    // How many cells the last search explored (closed)
    int32 GetLastExploredCount() const { return LastExplored.Num(); }

protected:
    virtual void BeginPlay() override;

private:
    // Grid helpers
    void BuildGrid();
    bool WorldToCell(const FVector& WorldLocation, FIntPoint& OutCell) const;
    FVector CellToWorld(const FIntPoint& Cell) const;
    bool InBounds(const FIntPoint& Cell) const;
    bool IsBlocked(const FIntPoint& Cell) const;
    int32 ToIndex(const FIntPoint& Cell) const { return Cell.Y * GridWidth + Cell.X; }
    FIntPoint ToCell(int32 Index) const { return FIntPoint(Index % GridWidth, Index / GridWidth); }

    // A* helper
    float Heuristic(const FIntPoint& From, const FIntPoint& To) const;

    // Drawing
    void DrawPreview();

    TArray<bool> Blocked;            // one entry per cell
    TArray<FIntPoint> LastExplored;  // cells closed by the last search, in order
};
