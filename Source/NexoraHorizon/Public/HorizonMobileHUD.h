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

private:
    UFUNCTION()
    void OnJumpPressed();
    UFUNCTION()
    void OnJumpReleased();
    UFUNCTION()
    void OnSprintPressed();
    UFUNCTION()
    void OnSprintReleased();
    UFUNCTION()
    void OnCameraClicked();
    UFUNCTION()
    void OnInteractClicked();

    void AddActionButton(UCanvasPanel* Canvas, const FName& Name, const FText& Label, const FVector2D& Position, const FVector2D& Size, FSimpleDelegate Pressed = FSimpleDelegate(), FSimpleDelegate Released = FSimpleDelegate(), FSimpleDelegate Clicked = FSimpleDelegate());
};
