#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;

UCLASS()
class FIRST_GAME_API AMyActor : public AActor
{
    GENERATED_BODY()

public:

    AMyActor();

protected:

    virtual void BeginPlay() override;

    // Область обнаружения персонажа
    UPROPERTY(VisibleAnywhere, Category = "Pickup")
    TObjectPtr<USphereComponent> Trigger;

    // Модель предмета
    UPROPERTY(VisibleAnywhere, Category = "Pickup")
    TObjectPtr<UStaticMeshComponent> Mesh;

    // Обработка подбора предмета
    UFUNCTION()
    void OnOverlapBegin(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult
    );
};