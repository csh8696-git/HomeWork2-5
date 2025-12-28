// Fill out your copyright notice in the Description page of Project Settings.


#include "A_FirstActor.h"
#include "Engine/Engine.h"
#include "TimerManager.h"
#include "Engine/World.h"

// Sets default values
AA_FirstActor::AA_FirstActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//SetActorLocation(FVector(0.f, 50.f, 0.f));//시작 위치를 (0, 50, 0)으로 세팅

}

// Called when the game starts or when spawned
void AA_FirstActor::BeginPlay()
{
	Super::BeginPlay();

	FVector ActorLocation = GetActorLocation();//플로트 벡터 AL(인게임 정보 반영)

	if (GEngine)
	{
		SetActorLocation(FVector(0.f, 50.f, 0.f));	//시작 위치를 (0, 50, 0)으로 세팅
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, TEXT("Hi"));
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Actor : %s"), *GetName()));				 //엑터 이름 출력
		//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Actor : %s"), *ActorLocation.ToString()));//엑터 위치출력
		//for (int i = 0; i < 10; i++) { //10회 반복하기 위한 구문 이던 것 for문은 적절하지 않음.
		//}
		SetNewRandomDirection();

		GetWorldTimerManager().SetTimer(ActionTimer, this, &AA_FirstActor::DoRandomAction, ActionInterval, true);

	}
	UE_LOG(LogTemp, Warning,TEXT("Hello, World!"));
	
}

void AA_FirstActor::Tick(float DeltaTime) {
	Super::Tick(DeltaTime);
	if (ActionCount >= MaxActionCount || bActionCompleted) {
		return;
	}
	//이동
	float DeltaMove = MoveSpeed * DeltaTime;
	//AddActorWorldOffset(MoveDirection * MoveSpeed* DeltaTime, true);//속도 기준 출력이라 첫 움직임에 틱단위 출력되는 문제가 발생함
	AddActorWorldOffset(MoveDirection * DeltaMove, true);
	MoveDistance += DeltaMove;
	//회전
	const FRotator NewRotation = FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaTime, RotationSpeed);
	SetActorRotation(NewRotation);

	//완료 판정
	const float DistToTarget = FVector::Dist(GetActorLocation(), TargetLocation);
	const bool bMoveDone = DistToTarget <= MoveAcceptableDistance;//MoveDistance >= TargetMoveDistance;//이동했는지 판정하는 멤버 추가
	//float AngleDiff = FMath::Abs((GetActorRotation() - TargetRotation).GetNormalized().Yaw);
	//const float Distance = FVector::Dist(GetActorLocation(), GetActorLocation() + MoveDirection*MoveSpeed*DeltaTime);
	//if (Distance <= MoveAcceptableDistance && AngleDiff <= RotationAcceptableAngle) {
	//	bActionCompleted = true;
	//}//위와 연계해서 이동을 판정했던 함수
	const float RotError = FQuat::ErrorAutoNormalize(GetActorQuat(), TargetRotation.Quaternion());//크아악
	const bool bRotateDone = RotError <= 0.01f;//AngleDiff <= RotationAcceptableAngle;

	if (bMoveDone && bRotateDone) { //이동과 회전이 완료되는 순간을 기록
		bActionCompleted = true;


#if WITH_EDITOR
		if (GEngine) {
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, FString::Printf(TEXT("Actor Location: %s"), *GetActorLocation().ToString()));
		}
#endif
	}
}

void AA_FirstActor::DoRandomAction() {
	SetNewRandomDirection();
	ActionCount++;

#if WITH_EDITOR

	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Yellow, FString::Printf(TEXT("Action : %d / %d"), ActionCount, MaxActionCount));
	}//행동 횟수/제한 횟수 출력
#endif
	if (ActionCount >= MaxActionCount) {
		GetWorldTimerManager().ClearTimer(ActionTimer);
#if WITH_EDITOR
		if (GEngine) {
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, FString::Printf(TEXT("Finished")));
		}//완료 시 Finished 출력
#endif
	}
}
void AA_FirstActor::SetNewRandomDirection() {
	MoveDirection = FMath::VRand();
	//MoveDirection.Z = 0.f; z축을 0으로 고정하기 위한 값
	MoveDirection.Z = FMath::Abs(MoveDirection.Z);//z축을 음수로 보내지 않기 위한 제한
	MoveDirection.Normalize();

	//TargetRotation = FRotator(0.f, MoveDirection.Rotation().Yaw, 0.f); //z축을 고정하는 함수
	//const float MoveDistance = 300.f;
	StartLocation = GetActorLocation(); //시작 위치 보관
	TargetLocation = StartLocation + MoveDirection * TargetMoveDistance; //시작위치에서 이동한 위치를 저장
	TargetRotation = MoveDirection.Rotation();
#if WITH_EDITOR
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("New Actor Direction : %s"), *MoveDirection.ToString()));
	}

#endif
}



// Called every frame
//void AA_FirstActor::Tick(float DeltaTime)
//{
//	Super::Tick(DeltaTime);
//
//}


//if (GEngine) {
//MoveDirection = FMath::VRand();
//MoveDirection.Z = 0.f;
//MoveDirection.Normalize();
//
//TargetRotation = FRotator(0.f, MoveDirection.Rotation().Yaw, 0.f);
//}