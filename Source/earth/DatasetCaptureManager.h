#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DatasetCaptureManager.generated.h"

class ASceneCapture2D;
class UTextureRenderTarget2D;
class USceneCaptureComponent2D;

UCLASS()
class EARTH_API ADatasetCaptureManager : public AActor
{
	GENERATED_BODY()

public:
	ADatasetCaptureManager();

	UPROPERTY(EditAnywhere, Category = "Dataset")
	TObjectPtr<AActor> SatelliteActor;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	TObjectPtr<AActor> EarthActor;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	FString SatelliteName = TEXT("ROOSTER1");

	UPROPERTY(EditAnywhere, Category = "Dataset")
	FString BackgroundName = TEXT("earth");

	UPROPERTY(EditAnywhere, Category = "Dataset")
	int32 DistanceKmLabel = 20;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	int32 ResolutionX = 1024;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	int32 ResolutionY = 1024;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	float FovDegrees = 10.0f;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	float CameraDistanceMultiplier = 6.0f;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	float MinCameraDistanceUe = 1800.0f;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	TArray<int32> PhiDegrees;

	UFUNCTION(CallInEditor, Category = "Dataset")
	void GenerateMinimalRgbDataset();

private:
	UPROPERTY(Transient)
	TObjectPtr<USceneCaptureComponent2D> CaptureComponent;

	UPROPERTY(Transient)
	TObjectPtr<UTextureRenderTarget2D> RenderTarget;

	AActor* ResolveActor(const FString& PreferredLabel, const TArray<FString>& LabelFragments) const;
	void ConfigureCapture();
	bool CapturePng(const FString& OutputDirectory, const FString& FileName);
	bool WriteCameraJson(const FString& OutputDirectory, const TArray<TSharedPtr<FJsonValue>>& Records) const;

	static FString GetActorLabelSafe(const AActor* Actor);
	static FVector GetSafeDirection(const FVector& Vector);
	static TSharedPtr<FJsonValue> MakeNumberArray(const FVector& Vector);
	static TSharedPtr<FJsonValue> MakeNumberArray(const FRotator& Rotator);
	static TSharedPtr<FJsonValue> MakeIntArray(int32 X, int32 Y);
};
