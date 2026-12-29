#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HorizonMobileHUD.generated.h"

class UButton;
class UCanvasPanel;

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
    UFUNCTION() void OnJumpPressed();
    UFUNCTION() void OnJumpReleased();
    UFUNCTION() void OnSprintPressed();
    UFUNCTION() void OnSprintReleased();
    UFUNCTION() void OnCameraClicked();
    UFUNCTION() void OnInteractClicked();
    UFUNCTION() void OnBrakePressed();
    UFUNCTION() void OnBrakeReleased();
    UFUNCTION() void OnExitVehicleClicked();
    UButton* AddActionButton(UCanvasPanel* Canvas, FName Name, const FText& Label, const FVector2D& Position);
};
