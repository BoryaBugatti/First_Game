#include "MyActor.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"


// Конструктор
AMyActor::AMyActor()
{
    // Отключаем выполнение Tick каждый кадр
    PrimaryActorTick.bCanEverTick = false;

    // Создаём сферу обнаружения
    Trigger = CreateDefaultSubobject<USphereComponent>(
        TEXT("Trigger")
    );

    SetRootComponent(Trigger);

    // Радиус обнаружения — 100 сантиметров
    Trigger->InitSphereRadius(100.0f);

    // Настраиваем обнаружение персонажа
    Trigger->SetCollisionProfileName(
        TEXT("OverlapOnlyPawn")
    );

    Trigger->SetGenerateOverlapEvents(true);


    // Создаём визуальную модель предмета
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(
        TEXT("Mesh")
    );

    Mesh->SetupAttachment(RootComponent);


    // Загружаем стандартную сферу Unreal Engine
    static ConstructorHelpers::FObjectFinder<UStaticMesh>
        SphereAsset(
            TEXT("/Engine/BasicShapes/Sphere.Sphere")
        );

    if (SphereAsset.Succeeded())
    {
        Mesh->SetStaticMesh(SphereAsset.Object);
    }

    // Уменьшаем модель
    Mesh->SetRelativeScale3D(
        FVector(0.35f, 0.35f, 0.5f)
    );

    // Отключаем столкновения у визуальной модели
    Mesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );
}


// Начало игры
void AMyActor::BeginPlay()
{
    Super::BeginPlay();

    // Подписываемся на событие входа в область
    Trigger->OnComponentBeginOverlap.AddDynamic(
        this,
        &AMyActor::OnOverlapBegin
    );
}


// Обработка столкновения
void AMyActor::OnOverlapBegin(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult
)
{
    // Проверяем, является ли объект персонажем
    ACharacter* Character = Cast<ACharacter>(OtherActor);

    if (Character == nullptr)
    {
        return;
    }

    // Выводим сообщение
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            3.0f,
            FColor::Green,
            TEXT("Зелье подобрано!")
        );
    }

    // Удаляем предмет
    Destroy();
}