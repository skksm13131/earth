#include "DatasetCaptureManager.h"

#include "Components/SceneCaptureComponent2D.h"
#include "Dom/JsonObject.h"
#include "EngineUtils.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

ADatasetCaptureManager::ADatasetCaptureManager()
{
	PrimaryActorTick.bCanEverTick = false;

	CaptureComponent = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("DatasetCapture"));
	SetRootComponent(CaptureComponent);

	PhiDegrees = {0, 90, 180, 270};
}

void ADatasetCaptureManager::GenerateMinimalRgbDataset()
{
	AActor* TargetSatellite = SatelliteActor.Get();
	if (!TargetSatellite)
	{
		TargetSatellite = ResolveActor(SatelliteName, {TEXT("rooster"), TEXT("mev")});
	}

	AActor* TargetEarth = EarthActor.Get();
	if (!TargetEarth)
	{
		TargetEarth = ResolveActor(TEXT("Earth_bp"), {TEXT("earth")});
	}

	if (!TargetSatellite || !TargetEarth)
	{
		UE_LOG(LogTemp, Error, TEXT("DatasetCaptureManager: missing satellite or earth actor."));
		return;
	}

	SatelliteName = GetActorLabelSafe(TargetSatellite);

	ConfigureCapture();

	FVector EarthCenter;
	FVector EarthExtent;
	TargetEarth->GetActorBounds(false, EarthCenter, EarthExtent);

	FVector SatelliteCenter;
	FVector SatelliteExtent;
	TargetSatellite->GetActorBounds(false, SatelliteCenter, SatelliteExtent);

	const float SatelliteRadius = FMath::Max3(SatelliteExtent.X, SatelliteExtent.Y, SatelliteExtent.Z);
	const float CameraDistance = FMath::Max(SatelliteRadius * CameraDistanceMultiplier, MinCameraDistanceUe);
	const FVector Radial = GetSafeDirection(SatelliteCenter - EarthCenter);
	FVector Right = FVector::CrossProduct(FVector::UpVector, Radial).GetSafeNormal();
	if (Right.IsNearlyZero())
	{
		Right = FVector::RightVector;
	}
	const FVector Up = FVector::CrossProduct(Radial, Right).GetSafeNormal();

	const FString OutputDirectory = FPaths::Combine(
		FPaths::ProjectSavedDir(),
		TEXT("DatasetTest"),
		BackgroundName,
		FString::Printf(TEXT("%s_%d"), *SatelliteName, DistanceKmLabel));
	const FString FullImageDirectory = FPaths::Combine(OutputDirectory, TEXT("full_image"));
	IFileManager::Get().MakeDirectory(*FullImageDirectory, true);

	TArray<TSharedPtr<FJsonValue>> Records;
	int32 Index = 1;
	for (const int32 PhiDeg : PhiDegrees)
	{
		const float PhiRad = FMath::DegreesToRadians(static_cast<float>(PhiDeg));
		const FVector Lateral = (Right * FMath::Cos(PhiRad) + Up * FMath::Sin(PhiRad)).GetSafeNormal();

		// Keep Earth behind the spacecraft, with a small lateral offset for view diversity.
		const FVector ViewDirection = (Radial + Lateral * 0.18f).GetSafeNormal();
		const FVector CameraLocation = SatelliteCenter + ViewDirection * CameraDistance;
		const FRotator CameraRotation = (SatelliteCenter - CameraLocation).Rotation();

		SetActorLocation(CameraLocation);
		SetActorRotation(CameraRotation);

		const FString ImageId = FString::Printf(TEXT("%06d_th090_ph%03d_B"), Index, PhiDeg);
		const FString FileName = ImageId + TEXT(".png");
		if (!CapturePng(FullImageDirectory, FileName))
		{
			UE_LOG(LogTemp, Error, TEXT("DatasetCaptureManager: failed to capture %s."), *FileName);
			continue;
		}

		TSharedPtr<FJsonObject> Record = MakeShared<FJsonObject>();
		Record->SetStringField(TEXT("image_id"), ImageId);
		Record->SetStringField(TEXT("satellite_name"), SatelliteName);
		Record->SetStringField(TEXT("background"), BackgroundName);
		Record->SetNumberField(TEXT("distance_km"), DistanceKmLabel);
		Record->SetNumberField(TEXT("theta_deg"), 90);
		Record->SetNumberField(TEXT("phi_deg"), PhiDeg);
		Record->SetStringField(TEXT("exposure_level"), TEXT("B"));
		Record->SetStringField(TEXT("image_path"), TEXT("full_image/") + FileName);
		Record->SetArrayField(TEXT("camera_position"), MakeNumberArray(CameraLocation)->AsArray());
		Record->SetArrayField(TEXT("camera_rotation"), MakeNumberArray(CameraRotation)->AsArray());
		Record->SetNumberField(TEXT("fov"), FovDegrees);
		Record->SetArrayField(TEXT("resolution"), MakeIntArray(ResolutionX, ResolutionY)->AsArray());
		Record->SetArrayField(TEXT("earth_position"), MakeNumberArray(EarthCenter)->AsArray());
		Record->SetArrayField(TEXT("satellite_position"), MakeNumberArray(SatelliteCenter)->AsArray());
		Record->SetNumberField(TEXT("satellite_radius_ue"), SatelliteRadius);
		Record->SetNumberField(TEXT("camera_distance_ue"), CameraDistance);
		Records.Add(MakeShared<FJsonValueObject>(Record));

		++Index;
	}

	if (WriteCameraJson(OutputDirectory, Records))
	{
		UE_LOG(LogTemp, Display, TEXT("DatasetCaptureManager: wrote %d images to %s"), Records.Num(), *OutputDirectory);
	}
}

AActor* ADatasetCaptureManager::ResolveActor(const FString& PreferredLabel, const TArray<FString>& LabelFragments) const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}

	const FString PreferredLower = PreferredLabel.ToLower();
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		AActor* Actor = *It;
		if (!Actor || Actor == this)
		{
			continue;
		}

		const FString Label = GetActorLabelSafe(Actor);
		if (!PreferredLower.IsEmpty() && Label.ToLower() == PreferredLower)
		{
			return Actor;
		}
	}

	for (TActorIterator<AActor> It(World); It; ++It)
	{
		AActor* Actor = *It;
		if (!Actor || Actor == this)
		{
			continue;
		}

		const FString LowerLabel = GetActorLabelSafe(Actor).ToLower();
		for (const FString& Fragment : LabelFragments)
		{
			if (LowerLabel.Contains(Fragment.ToLower()))
			{
				return Actor;
			}
		}
	}

	return nullptr;
}

void ADatasetCaptureManager::ConfigureCapture()
{
	if (!RenderTarget)
	{
		RenderTarget = NewObject<UTextureRenderTarget2D>(this, TEXT("DatasetRgbRenderTarget"));
	}

	RenderTarget->RenderTargetFormat = RTF_RGBA8;
	RenderTarget->ClearColor = FLinearColor::Black;
	RenderTarget->bAutoGenerateMips = false;
	RenderTarget->InitAutoFormat(ResolutionX, ResolutionY);
	RenderTarget->UpdateResourceImmediate(true);

	CaptureComponent->TextureTarget = RenderTarget;
	CaptureComponent->FOVAngle = FovDegrees;
	CaptureComponent->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
	CaptureComponent->bCaptureEveryFrame = false;
	CaptureComponent->bCaptureOnMovement = false;
	CaptureComponent->ShowFlags.SetTemporalAA(true);
	CaptureComponent->ShowFlags.SetMotionBlur(false);
}

bool ADatasetCaptureManager::CapturePng(const FString& OutputDirectory, const FString& FileName)
{
	if (!CaptureComponent || !RenderTarget)
	{
		return false;
	}

	CaptureComponent->CaptureScene();
	FlushRenderingCommands();
	UKismetRenderingLibrary::ExportRenderTarget(this, RenderTarget, OutputDirectory, FileName);
	return FPaths::FileExists(FPaths::Combine(OutputDirectory, FileName));
}

bool ADatasetCaptureManager::WriteCameraJson(const FString& OutputDirectory, const TArray<TSharedPtr<FJsonValue>>& Records) const
{
	IFileManager::Get().MakeDirectory(*OutputDirectory, true);
	const FString JsonPath = FPaths::Combine(OutputDirectory, TEXT("camera.json"));

	FString JsonText;
	const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&JsonText);
	if (!FJsonSerializer::Serialize(Records, Writer))
	{
		return false;
	}

	return FFileHelper::SaveStringToFile(JsonText, *JsonPath, FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
}

FString ADatasetCaptureManager::GetActorLabelSafe(const AActor* Actor)
{
	if (!Actor)
	{
		return FString();
	}

#if WITH_EDITOR
	return Actor->GetActorLabel();
#else
	return Actor->GetName();
#endif
}

FVector ADatasetCaptureManager::GetSafeDirection(const FVector& Vector)
{
	if (Vector.IsNearlyZero())
	{
		return FVector::ForwardVector;
	}
	return Vector.GetSafeNormal();
}

TSharedPtr<FJsonValue> ADatasetCaptureManager::MakeNumberArray(const FVector& Vector)
{
	TArray<TSharedPtr<FJsonValue>> Values;
	Values.Add(MakeShared<FJsonValueNumber>(Vector.X));
	Values.Add(MakeShared<FJsonValueNumber>(Vector.Y));
	Values.Add(MakeShared<FJsonValueNumber>(Vector.Z));
	return MakeShared<FJsonValueArray>(Values);
}

TSharedPtr<FJsonValue> ADatasetCaptureManager::MakeNumberArray(const FRotator& Rotator)
{
	TArray<TSharedPtr<FJsonValue>> Values;
	Values.Add(MakeShared<FJsonValueNumber>(Rotator.Roll));
	Values.Add(MakeShared<FJsonValueNumber>(Rotator.Pitch));
	Values.Add(MakeShared<FJsonValueNumber>(Rotator.Yaw));
	return MakeShared<FJsonValueArray>(Values);
}

TSharedPtr<FJsonValue> ADatasetCaptureManager::MakeIntArray(int32 X, int32 Y)
{
	TArray<TSharedPtr<FJsonValue>> Values;
	Values.Add(MakeShared<FJsonValueNumber>(X));
	Values.Add(MakeShared<FJsonValueNumber>(Y));
	return MakeShared<FJsonValueArray>(Values);
}
