// GridPathfinder.cpp
// GAP5505 AI for Games - Week 1 Session 2 (STARTER: complete FindPath)

#include "GridPathfinder.h"

#include "Algo/Reverse.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"

namespace
{
    // One entry in the OPEN list: a cell index and its f = g + h score
    struct FOpenEntry
    {
        int32 Index;
        float F;
    };

    // The heap keeps the entry with the LOWEST f at the top
    struct FLowestF
    {
        bool operator()(const FOpenEntry& A, const FOpenEntry& B) const { return A.F < B.F; }
    };

    const float DiagonalCost = 1.41421356f;   // sqrt(2)
}

AGridPathfinder::AGridPathfinder()
{
    PrimaryActorTick.bCanEverTick = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

void AGridPathfinder::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    DrawPreview();   // runs in the editor whenever this actor is moved or edited
}

void AGridPathfinder::BeginPlay()
{
    Super::BeginPlay();
    BuildGrid();
    DrawPreview();
}

void AGridPathfinder::Recalculate()
{
    DrawPreview();
}

// ============================================================================
// Grid <-> world (the grid is centred on this actor; keep its rotation at 0)
// ============================================================================

FVector AGridPathfinder::CellToWorld(const FIntPoint& Cell) const
{
    const float X = (Cell.X - GridWidth * 0.5f + 0.5f) * CellSize;
    const float Y = (Cell.Y - GridHeight * 0.5f + 0.5f) * CellSize;
    return GetActorLocation() + FVector(X, Y, 0.f);
}

bool AGridPathfinder::WorldToCell(const FVector& WorldLocation, FIntPoint& OutCell) const
{
    const FVector Local = WorldLocation - GetActorLocation();
    OutCell.X = FMath::FloorToInt(Local.X / CellSize + GridWidth * 0.5f);
    OutCell.Y = FMath::FloorToInt(Local.Y / CellSize + GridHeight * 0.5f);
    return InBounds(OutCell);
}

bool AGridPathfinder::InBounds(const FIntPoint& Cell) const
{
    return Cell.X >= 0 && Cell.Y >= 0 && Cell.X < GridWidth && Cell.Y < GridHeight;
}

bool AGridPathfinder::IsBlocked(const FIntPoint& Cell) const
{
    if (!InBounds(Cell) || !Blocked.IsValidIndex(ToIndex(Cell)))
    {
        return true;   // outside the grid counts as blocked
    }
    return Blocked[ToIndex(Cell)];
}

// ============================================================================
// Build the grid: which cells have something standing on them?
// ============================================================================

void AGridPathfinder::BuildGrid()
{
    Blocked.Init(false, GridWidth * GridHeight);

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    // Only level geometry counts as an obstacle, not characters
    FCollisionObjectQueryParams ObstacleTypes;
    ObstacleTypes.AddObjectTypesToQuery(ECC_WorldStatic);
    ObstacleTypes.AddObjectTypesToQuery(ECC_WorldDynamic);

    FCollisionQueryParams Params(SCENE_QUERY_STAT(GridBuild), false, this);

    // A box slightly smaller than a cell, floating just above the floor
    const FCollisionShape Box = FCollisionShape::MakeBox(
        FVector(CellSize * 0.45f, CellSize * 0.45f, ObstacleCheckHeight * 0.5f));
    const FVector Lift(0.f, 0.f, 30.f + ObstacleCheckHeight * 0.5f);

    for (int32 Y = 0; Y < GridHeight; ++Y)
    {
        for (int32 X = 0; X < GridWidth; ++X)
        {
            const FIntPoint Cell(X, Y);
            Blocked[ToIndex(Cell)] = World->OverlapAnyTestByObjectType(
                CellToWorld(Cell) + Lift, FQuat::Identity, ObstacleTypes, Box, Params);
        }
    }
}

// ============================================================================
// A*
// ============================================================================

float AGridPathfinder::Heuristic(const FIntPoint& From, const FIntPoint& To) const
{
    const float DX = FMath::Abs(From.X - To.X);
    const float DY = FMath::Abs(From.Y - To.Y);

    // 8 directions: octile distance. 4 directions: Manhattan distance.
    const float Steps = bAllowDiagonal
        ? (FMath::Max(DX, DY) - FMath::Min(DX, DY)) + DiagonalCost * FMath::Min(DX, DY)
        : DX + DY;

    return Steps * CellSize * HeuristicWeight;
}

TArray<FVector> AGridPathfinder::FindPath(const FVector& WorldStart, const FVector& WorldGoal)
{
    LastExplored.Reset();
    if (Blocked.Num() != GridWidth * GridHeight)
    {
        BuildGrid();
    }

    FIntPoint Start, Goal;
    if (!WorldToCell(WorldStart, Start) || !WorldToCell(WorldGoal, Goal) || IsBlocked(Start) || IsBlocked(Goal))
    {
        return {};   // start or goal is outside the grid or inside an obstacle
    }

    // The "notebook": one entry per cell
    const int32 NumCells = GridWidth * GridHeight;
    TArray<float> GCost;   GCost.Init(TNumericLimits<float>::Max(), NumCells);   // best cost found so far ("infinity")
    TArray<int32> Parent;  Parent.Init(INDEX_NONE, NumCells);                   // where we came from
    TArray<bool>  Closed;  Closed.Init(false, NumCells);                        // finished cells

    // OPEN list as a heap: Open.HeapPush({ Index, F }, FLowestF())  and  Open.HeapPop(Entry, FLowestF())
    TArray<FOpenEntry> Open;
    
    static const FIntPoint Directions[8] = {
        FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1),    // straight
        FIntPoint(1, 1), FIntPoint(1, -1), FIntPoint(-1, 1), FIntPoint(-1, -1)   // diagonal
    };
    const int32 NumDirections = bAllowDiagonal ? 8 : 4;
    bool bFound = false;

    // TODO 1: put Start in OPEN with g = 0
    //         (set GCost for Start, then HeapPush it with f = Heuristic(Start, Goal))
    GCost[ToIndex(Start)] = 0;
    Open.HeapPush({ ToIndex(Start), Heuristic(Start, Goal)}, FLowestF());
    
    // TODO 2: while OPEN is not empty:
    while (!Open.IsEmpty())
    {
    //   a) HeapPop the entry with the lowest f into 'Current'
        FOpenEntry current;
        Open.HeapPop(current, FLowestF());
    //   b) if that cell is already Closed, skip it (continue)
        if (Closed[current.Index] == true) { continue; }

    //   c) mark it Closed, and add it to LastExplored (for drawing)
        Closed[current.Index] = true;
        LastExplored.Add(current.F);

    //   d) if it is the Goal: bFound = true and break
        if (ToCell(current.Index) == Goal)
        {
            bFound = true;
            break;
        }
    //   e) for each of the NumDirections neighbours (Next = Cell + Directions[D]):
        for(int d = 0; d < NumDirections; d++)
        {
            FIntPoint currentCell = ToCell(current.Index);
            FIntPoint nextCell = currentCell + Directions[d];
    //        - skip it if IsBlocked(Next) or it is Closed
            if (IsBlocked(nextCell) || Closed[ToIndex(nextCell)])
            {
                continue;
            }
    //        - diagonal? skip it if either side cell is blocked (no corner cutting)
            //if (bAllowDiagonal == true)
            //{
            //    
            //}
    //        - NewG = GCost of current + step cost (CellSize, or DiagonalCost * CellSize)
            float StepCost = CellSize;

            float newG = GCost[current.Index] + StepCost;

    //        - if NewG < GCost of Next: update GCost and Parent, then HeapPush Next
    //          with f = NewG + Heuristic(Next, Goal)
            if (newG < GCost[ToIndex(nextCell)])
            {
                GCost[ToIndex(nextCell)] = newG;
                Parent[ToIndex(nextCell)] = current.Index;

                Open.HeapPush({ToIndex(nextCell), newG + Heuristic(nextCell, Goal)}, FLowestF());
            }
        }
    }

    if (!bFound)
    {
        return {};
    }

    // TODO 3: build the path. Start at the Goal index, follow Parent[] until INDEX_NONE,
    //         adding CellToWorld(ToCell(Index)) each time. Then Algo::Reverse(Path).
    TArray<FVector> Path;

    int i = ToIndex(Goal);
    while (i != INDEX_NONE)
    {
        Path.Add(CellToWorld(ToCell(i)));
        i = Parent[i];
    }

    Algo::Reverse(Path);

    return Path;
}

// ============================================================================
// Visualisation (persistent debug drawing, works in the editor and in Play)
// ============================================================================

void AGridPathfinder::DrawPreview()
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    FlushPersistentDebugLines(World);
    BuildGrid();

    const FVector Origin = GetActorLocation();
    const FVector WorldStart = Origin + PreviewStart;
    const FVector WorldGoal = Origin + PreviewGoal;
    const TArray<FVector> Path = FindPath(WorldStart, WorldGoal);
    const FVector Up(0.f, 0.f, 3.f);

    if (bShowGrid)
    {
        const FVector Corner = Origin - FVector(GridWidth * CellSize * 0.5f, GridHeight * CellSize * 0.5f, 0.f) + Up;
        for (int32 X = 0; X <= GridWidth; ++X)
        {
            DrawDebugLine(World, Corner + FVector(X * CellSize, 0.f, 0.f),
                Corner + FVector(X * CellSize, GridHeight * CellSize, 0.f), FColor(80, 80, 80), true);
        }
        for (int32 Y = 0; Y <= GridHeight; ++Y)
        {
            DrawDebugLine(World, Corner + FVector(0.f, Y * CellSize, 0.f),
                Corner + FVector(GridWidth * CellSize, Y * CellSize, 0.f), FColor(80, 80, 80), true);
        }
    }

    // Blocked cells: red
    for (int32 i = 0; i < Blocked.Num(); ++i)
    {
        if (Blocked[i])
        {
            DrawDebugSolidBox(World, CellToWorld(ToCell(i)) + Up,
                FVector(CellSize * 0.45f, CellSize * 0.45f, 2.f), FColor(200, 40, 40), true);
        }
    }

    // Explored cells: blue (explored first) to purple (explored last)
    if (bShowExplored)
    {
        for (int32 i = 0; i < LastExplored.Num(); ++i)
        {
            const float T = LastExplored.Num() > 1 ? float(i) / (LastExplored.Num() - 1) : 0.f;
            const FColor Color = FLinearColor::LerpUsingHSV(FLinearColor(0.f, 0.4f, 1.f), FLinearColor(0.8f, 0.f, 1.f), T).ToFColor(true);
            DrawDebugSolidBox(World, CellToWorld(LastExplored[i]) + Up * 2.f,
                FVector(CellSize * 0.25f, CellSize * 0.25f, 2.f), Color, true);
        }
    }

    // The path: green
    for (int32 i = 0; i + 1 < Path.Num(); ++i)
    {
        DrawDebugLine(World, Path[i] + FVector(0, 0, 15.f), Path[i + 1] + FVector(0, 0, 15.f), FColor::Green, true, -1.f, 0, 8.f);
    }
    DrawDebugSphere(World, WorldStart + FVector(0, 0, 30.f), 30.f, 12, FColor::Green, true);
    DrawDebugSphere(World, WorldGoal + FVector(0, 0, 30.f), 30.f, 12, FColor::Red, true);

    UE_LOG(LogTemp, Display, TEXT("[GridPathfinder] Explored %d cells, path %d cells%s"),
        LastExplored.Num(), Path.Num(), Path.Num() == 0 ? TEXT("  (NO PATH)") : TEXT(""));
}
