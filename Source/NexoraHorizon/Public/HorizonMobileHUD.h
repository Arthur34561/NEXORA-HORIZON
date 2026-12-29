#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HorizonMobileHUD.generated.h"

class UButton;
class UCanvasPanel;
class UTextBlock;

UCLASS()
class NEXORAHORIZON_API UHorizonMobileHUD : public UUserWidget
{
    GENERATED_BODY()
protected:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
private:
    UPROPERTY(Transient) TObjectPtr<UButton> JumpButton;
    UPROPERTY(Transient) TObjectPtr<UButton> SprintButton;
    UPROPERTY(Transient) TObjectPtr<UButton> CameraButton;
    UPROPERTY(Transient) TObjectPtr<UButton> InteractButton;
    UPROPERTY(Transient) TObjectPtr<UButton> BrakeButton;
    UPROPERTY(Transient) TObjectPtr<UButton> ExitVehicleButton;
    UPROPERTY(Transient) TObjectPtr<UButton> SettingsButton;
    UPROPERTY(Transient) TObjectPtr<UButton> SensitivityDownButton;
    UPROPERTY(Transient) TObjectPtr<UButton> SensitivityUpButton;
    UPROPERTY(Transient) TObjectPtr<UButton> HudScaleDownButton;
    UPROPERTY(Transient) TObjectPtr<UButton> HudScaleUpButton;
    UPROPERTY(Transient) TObjectPtr<UButton> GraphicsButton;
    UPROPERTY(Transient) TObjectPtr<UButton> DistanceButton;
    UPROPERTY(Transient) TObjectPtr<UButton> ShadowsButton;
    UPROPERTY(Transient) TObjectPtr<UButton> FpsButton;
    UPROPERTY(Transient) TObjectPtr<UButton> AutoPerformanceButton;
    UPROPERTY(Transient) TObjectPtr<UTextBlock> SettingsStatusText;
    UPROPERTY(Transient) TObjectPtr<UCanvasPanel> RootCanvas;
    bool bSettingsOpen = false;
    float CameraSensitivity = 1.0f;
    float HudButtonScale = 1.0f;
    int32 GraphicsQuality = 1;
    int32 ViewDistanceQuality = 1;
    int32 ShadowQuality = 1;
    int32 FpsLimit = 45;
    bool bAutoPerformanceEnabled = true;
    float PerformanceSampleTime = 0.0f;
    float PerformanceDeltaSum = 0.0f;
    int32 PerformanceFrameCount = 0;
    float LowPerformanceDuration = 0.0f;
    float HighPerformanceDuration = 0.0f;
    UFUNCTION() void OnJumpPressed();
    UFUNCTION() void OnJumpReleased();
    UFUNCTION() void OnSprintPressed();
    UFUNCTION() void OnSprintReleased();
    UFUNCTION() void OnCameraClicked();
    UFUNCTION() void OnInteractClicked();
    UFUNCTION() void OnBrakePressed();
    UFUNCTION() void OnBrakeReleased();
    UFUNCTION() void OnExitVehicleClicked();
    UFUNCTION() void OnSettingsClicked();
    UFUNCTION() void OnSensitivityDown();
    UFUNCTION() void OnSensitivityUp();
    UFUNCTION() void OnHudScaleDown();
    UFUNCTION() void OnHudScaleUp();
    UFUNCTION() void OnGraphicsClicked();
    UFUNCTION() void OnDistanceClicked();
    UFUNCTION() void OnShadowsClicked();
    UFUNCTION() void OnFpsClicked();
    UFUNCTION() void OnAutoPerformanceClicked();
    void UpdateAdaptivePerformance(float InDeltaTime);
    void ApplyPerformanceSettings();
    void RefreshSettingsUI();
    void LoadSavedSettings();
    void SaveSettings();
    void ApplyHudButtonScale();
    UButton* AddActionButton(UCanvasPanel* Canvas, FName Name, const FText& Label, const FVector2D& Position);
};
