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
	int32 DistanceKmLabel = 10;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	TArray<int32> DistanceKmLabels;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	TArray<float> TargetImageFractions;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	bool bUseImageFractionDistances = false;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	float KmToUe = 3500.0f;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	int32 ResolutionX = 1920;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	int32 ResolutionY = 1080;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	float FovDegrees = 6.0f;

	UPROPERTY(EditAnywhere, Category = "Dataset")
	float LateralViewStrength = 0.9f;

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
	float CalculateCameraDistance(float SatelliteRadius, int32 DistanceLabel, int32 DistanceIndex, float& OutTargetImageFraction) const;
};
