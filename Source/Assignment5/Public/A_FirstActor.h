// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "A_FirstActor.generated.h"

UCLASS()
class ASSIGNMENT5_API AA_FirstActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AA_FirstActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	//virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, category="RandomAction|Setting")
	float MoveSpeed = 200.f;

	UPROPERTY(EditAnywhere, category = "RandomAction|Setting")
	float RotationSpeed = 2.f;

	UPROPERTY(EditAnywhere, category = "RandomAction|Setting")
	float ActionInterval = 1.0f;

	int32 ActionCount = 0;
	int32 MaxActionCount = 10;

	FVector MoveDirection;
	FRotator TargetRotation;
	FVector StartLocation;
	FVector TargetLocation;

	FTimerHandle ActionTimer;
	//시간 이 아닌 행동 완료를 기준으로 좌표를 출력하기 위한 멤버 셋
	bool bActionCompleted = false;
	float MoveDistance = 0.f;
	float TargetMoveDistance = 300.f;

	float MoveAcceptableDistance = 30.f;
	float RotationAcceptableAngle = 5.f;

	void DoRandomAction();
	void SetNewRandomDirection();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
