#include "HorizonMobileHUD.h"
#include "HorizonCharacter.h"
#include "HorizonVehiclePawn.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "GameFramework/GameUserSettings.h"
#include "Misc/ConfigCacheIni.h"

void UHorizonMobileHUD::NativeConstruct()
{
    Super::NativeConstruct();
    UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("MobileRoot"));
    if (!Canvas) return;
    WidgetTree->RootWidget = Canvas;
    RootCanvas = Canvas;
    UTextBlock* Brand = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Brand"));
    Brand->SetText(FText::FromString(TEXT("NEXORA  |  HORIZON")));
    Brand->SetColorAndOpacity(FSlateColor(FLinearColor(0.25f, 0.78f, 1.0f, 0.95f)));
    if (UCanvasPanelSlot* BrandSlot = Canvas->AddChildToCanvas(Brand))
    {
        BrandSlot->SetAnchors(FAnchors(0.0f, 0.0f));
        BrandSlot->SetPosition(FVector2D(24.0f, 20.0f));
        BrandSlot->SetSize(FVector2D(320.0f, 44.0f));
    }
    JumpButton = AddActionButton(Canvas, TEXT("Jump"), FText::FromString(TEXT("JUMP")), FVector2D(-24.0f, -24.0f));
    SprintButton = AddActionButton(Canvas, TEXT("Sprint"), FText::FromString(TEXT("RUN")), FVector2D(-148.0f, -24.0f));
    CameraButton = AddActionButton(Canvas, TEXT("Camera"), FText::FromString(TEXT("CAM")), FVector2D(-24.0f, -92.0f));
    InteractButton = AddActionButton(Canvas, TEXT("Interact"), FText::FromString(TEXT("USE")), FVector2D(-148.0f, -92.0f));
    BrakeButton = AddActionButton(Canvas, TEXT("Brake"), FText::FromString(TEXT("BRAKE")), FVector2D(-24.0f, -24.0f));
    ExitVehicleButton = AddActionButton(Canvas, TEXT("ExitVehicle"), FText::FromString(TEXT("EXIT")), FVector2D(-148.0f, -24.0f));

    if (UGameUserSettings* UserSettings = UGameUserSettings::GetGameUserSettings())
    {
        GraphicsQuality = FMath::Clamp(UserSettings->GetOverallScalabilityLevel(), 0, 2);
    }
    LoadSavedSettings();
    if (UGameUserSettings* UserSettings = UGameUserSettings::GetGameUserSettings())
    {
        UserSettings->SetOverallScalabilityLevel(GraphicsQuality);
        UserSettings->ApplySettings(false);
    }
    SettingsButton = AddActionButton(Canvas, TEXT("Settings"), FText::FromString(TEXT("SETTINGS")), FVector2D(-24.0f, 24.0f));
    SensitivityDownButton = AddActionButton(Canvas, TEXT("SensitivityDown"), FText::FromString(TEXT("SENS -")), FVector2D(-24.0f, 94.0f));
    SensitivityUpButton = AddActionButton(Canvas, TEXT("SensitivityUp"), FText::FromString(TEXT("SENS +")), FVector2D(-148.0f, 94.0f));
    HudScaleDownButton = AddActionButton(Canvas, TEXT("HudScaleDown"), FText::FromString(TEXT("HUD -")), FVector2D(-24.0f, 164.0f));
    HudScaleUpButton = AddActionButton(Canvas, TEXT("HudScaleUp"), FText::FromString(TEXT("HUD +")), FVector2D(-148.0f, 164.0f));
    GraphicsButton = AddActionButton(Canvas, TEXT("Graphics"), FText::FromString(TEXT("GFX: MED")), FVector2D(-24.0f, 234.0f));
    SettingsStatusText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SettingsStatus"));
    SettingsStatusText->SetColorAndOpacity(FSlateColor(FLinearColor(0.25f, 0.78f, 1.0f, 1.0f)));
    if (UCanvasPanelSlot* StatusSlot = Canvas->AddChildToCanvas(SettingsStatusText))
    {
        StatusSlot->SetAnchors(FAnchors(1.0f, 0.0f));
        StatusSlot->SetAlignment(FVector2D(1.0f, 0.0f));
        StatusSlot->SetPosition(FVector2D(-24.0f, 310.0f));
        StatusSlot->SetSize(FVector2D(270.0f, 36.0f));
    }
    ApplyHudButtonScale();
    RefreshSettingsUI();
}

void UHorizonMobileHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    const bool bInVehicle = Cast<AHorizonVehiclePawn>(GetOwningPlayerPawn()) != nullptr;
    const ESlateVisibility CharacterVisibility = bInVehicle ? ESlateVisibility::Collapsed : ESlateVisibility::Visible;
    const ESlateVisibility VehicleVisibility = bInVehicle ? ESlateVisibility::Visible : ESlateVisibility::Collapsed;
    if (JumpButton) JumpButton->SetVisibility(CharacterVisibility);
    if (SprintButton) SprintButton->SetVisibility(CharacterVisibility);
    if (CameraButton) CameraButton->SetVisibility(CharacterVisibility);
    if (InteractButton) InteractButton->SetVisibility(CharacterVisibility);
    if (BrakeButton) BrakeButton->SetVisibility(VehicleVisibility);
    if (ExitVehicleButton) ExitVehicleButton->SetVisibility(VehicleVisibility);
    const ESlateVisibility MenuVisibility = bSettingsOpen ? ESlateVisibility::Visible : ESlateVisibility::Collapsed;
    if (SensitivityDownButton) SensitivityDownButton->SetVisibility(MenuVisibility);
    if (SensitivityUpButton) SensitivityUpButton->SetVisibility(MenuVisibility);
    if (HudScaleDownButton) HudScaleDownButton->SetVisibility(MenuVisibility);
    if (HudScaleUpButton) HudScaleUpButton->SetVisibility(MenuVisibility);
    if (GraphicsButton) GraphicsButton->SetVisibility(MenuVisibility);
    if (SettingsStatusText) SettingsStatusText->SetVisibility(MenuVisibility);
}

UButton* UHorizonMobileHUD::AddActionButton(UCanvasPanel* Canvas, FName Name, const FText& Label, const FVector2D& Position)
{
    if (!Canvas) return nullptr;
    UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), Name);
    UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Text->SetText(Label);
    Text->SetJustification(ETextJustify::Center);
    Text->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    Button->AddChild(Text);
    Button->SetIsFocusable(false);
    if (Name == TEXT("Jump"))
    {
        Button->OnPressed.AddDynamic(this, &UHorizonMobileHUD::OnJumpPressed);
        Button->OnReleased.AddDynamic(this, &UHorizonMobileHUD::OnJumpReleased);
    }
    else if (Name == TEXT("Sprint"))
    {
        Button->OnPressed.AddDynamic(this, &UHorizonMobileHUD::OnSprintPressed);
        Button->OnReleased.AddDynamic(this, &UHorizonMobileHUD::OnSprintReleased);
    }
    else if (Name == TEXT("Camera")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnCameraClicked);
    else if (Name == TEXT("Interact")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnInteractClicked);
    else if (Name == TEXT("Brake"))
    {
        Button->OnPressed.AddDynamic(this, &UHorizonMobileHUD::OnBrakePressed);
        Button->OnReleased.AddDynamic(this, &UHorizonMobileHUD::OnBrakeReleased);
    }
    else if (Name == TEXT("ExitVehicle")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnExitVehicleClicked);
    else if (Name == TEXT("Settings")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnSettingsClicked);
    else if (Name == TEXT("SensitivityDown")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnSensitivityDown);
    else if (Name == TEXT("SensitivityUp")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnSensitivityUp);
    else if (Name == TEXT("HudScaleDown")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnHudScaleDown);
    else if (Name == TEXT("HudScaleUp")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnHudScaleUp);
    else if (Name == TEXT("Graphics")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnGraphicsClicked);
    if (UCanvasPanelSlot* Slot = Canvas->AddChildToCanvas(Button))
    {
        const bool bSettingsControl = Name == TEXT("Settings") || Name == TEXT("SensitivityDown") || Name == TEXT("SensitivityUp") || Name == TEXT("HudScaleDown") || Name == TEXT("HudScaleUp") || Name == TEXT("Graphics");
        Slot->SetAnchors(bSettingsControl ? FAnchors(1.0f, 0.0f) : FAnchors(1.0f, 1.0f));
        Slot->SetAlignment(bSettingsControl ? FVector2D(1.0f, 0.0f) : FVector2D(1.0f, 1.0f));
        Slot->SetPosition(Position);
        Slot->SetSize(FVector2D(112.0f, 58.0f));
    }
    return Button;
}

void UHorizonMobileHUD::OnJumpPressed() { if (AHorizonCharacter* C = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) C->MobileJumpPressed(); }
void UHorizonMobileHUD::OnJumpReleased() { if (AHorizonCharacter* C = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) C->MobileJumpReleased(); }
void UHorizonMobileHUD::OnSprintPressed() { if (AHorizonCharacter* C = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) C->MobileSprintPressed(); }
void UHorizonMobileHUD::OnSprintReleased() { if (AHorizonCharacter* C = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) C->MobileSprintReleased(); }
void UHorizonMobileHUD::OnCameraClicked() { if (AHorizonCharacter* C = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) C->MobileToggleCamera(); }
void UHorizonMobileHUD::OnInteractClicked() { if (AHorizonCharacter* C = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) C->MobileInteract(); }
void UHorizonMobileHUD::OnBrakePressed() { if (AHorizonVehiclePawn* V = Cast<AHorizonVehiclePawn>(GetOwningPlayerPawn())) V->MobileBrakePressed(); }
void UHorizonMobileHUD::OnBrakeReleased() { if (AHorizonVehiclePawn* V = Cast<AHorizonVehiclePawn>(GetOwningPlayerPawn())) V->MobileBrakeReleased(); }
void UHorizonMobileHUD::OnExitVehicleClicked() { if (AHorizonVehiclePawn* V = Cast<AHorizonVehiclePawn>(GetOwningPlayerPawn())) V->MobileExitVehicle(); }


void UHorizonMobileHUD::OnSettingsClicked()
{
    bSettingsOpen = !bSettingsOpen;
    RefreshSettingsUI();
}

void UHorizonMobileHUD::OnSensitivityDown()
{
    CameraSensitivity = FMath::Clamp(CameraSensitivity - 0.1f, 0.2f, 2.0f);
    SaveSettings();
    RefreshSettingsUI();
}

void UHorizonMobileHUD::OnSensitivityUp()
{
    CameraSensitivity = FMath::Clamp(CameraSensitivity + 0.1f, 0.2f, 2.0f);
    SaveSettings();
    RefreshSettingsUI();
}

void UHorizonMobileHUD::OnHudScaleDown()
{
    HudButtonScale = FMath::Clamp(HudButtonScale - 0.1f, 0.7f, 1.4f);
    SaveSettings();
    ApplyHudButtonScale();
    RefreshSettingsUI();
}

void UHorizonMobileHUD::OnHudScaleUp()
{
    HudButtonScale = FMath::Clamp(HudButtonScale + 0.1f, 0.7f, 1.4f);
    SaveSettings();
    ApplyHudButtonScale();
    RefreshSettingsUI();
}

void UHorizonMobileHUD::OnGraphicsClicked()
{
    GraphicsQuality = (GraphicsQuality + 1) % 3;
    if (UGameUserSettings* UserSettings = UGameUserSettings::GetGameUserSettings())
    {
        UserSettings->SetOverallScalabilityLevel(GraphicsQuality);
        UserSettings->ApplySettings(false);
        UserSettings->SaveSettings();
    }
    SaveSettings();
    RefreshSettingsUI();
}

void UHorizonMobileHUD::ApplyHudButtonScale()
{
    const TArray<UButton*> Buttons = { JumpButton, SprintButton, CameraButton, InteractButton, BrakeButton, ExitVehicleButton };
    for (UButton* Button : Buttons)
    {
        if (Button)
        {
            if (UCanvasPanelSlot* Slot = Cast<UCanvasPanelSlot>(Button->Slot))
            {
                Slot->SetSize(FVector2D(112.0f, 58.0f) * HudButtonScale);
            }
        }
    }
}

void UHorizonMobileHUD::RefreshSettingsUI()
{
    const TCHAR* QualityLabel = GraphicsQuality == 0 ? TEXT("LOW") : (GraphicsQuality == 1 ? TEXT("MED") : TEXT("HIGH"));
    if (SettingsButton)
    {
        SettingsButton->SetBackgroundColor(bSettingsOpen ? FLinearColor(0.05f, 0.35f, 0.55f, 0.95f) : FLinearColor(0.04f, 0.08f, 0.12f, 0.82f));
    }
    if (GraphicsButton)
    {
        if (UTextBlock* Label = Cast<UTextBlock>(GraphicsButton->GetChildAt(0)))
        {
            Label->SetText(FText::FromString(FString::Printf(TEXT("GFX: %s"), QualityLabel)));
        }
    }
    if (SettingsStatusText)
    {
        SettingsStatusText->SetText(FText::FromString(FString::Printf(TEXT("CAM %.1fx   HUD %.1fx"), CameraSensitivity, HudButtonScale)));
    }
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn()))
    {
        Character->SetCameraSensitivity(CameraSensitivity);
    }
    if (AHorizonVehiclePawn* Vehicle = Cast<AHorizonVehiclePawn>(GetOwningPlayerPawn()))
    {
        Vehicle->SetCameraSensitivity(CameraSensitivity);
    }
}


void UHorizonMobileHUD::LoadSavedSettings()
{
    if (!GConfig) return;

    GConfig->GetFloat(TEXT("NEXORA.Mobile"), TEXT("CameraSensitivity"), CameraSensitivity, GGameIni);
    GConfig->GetFloat(TEXT("NEXORA.Mobile"), TEXT("HudButtonScale"), HudButtonScale, GGameIni);
    GConfig->GetInt(TEXT("NEXORA.Mobile"), TEXT("GraphicsQuality"), GraphicsQuality, GGameIni);

    CameraSensitivity = FMath::Clamp(CameraSensitivity, 0.2f, 2.0f);
    HudButtonScale = FMath::Clamp(HudButtonScale, 0.7f, 1.4f);
    GraphicsQuality = FMath::Clamp(GraphicsQuality, 0, 2);
}

void UHorizonMobileHUD::SaveSettings()
{
    if (!GConfig) return;

    GConfig->SetFloat(TEXT("NEXORA.Mobile"), TEXT("CameraSensitivity"), CameraSensitivity, GGameIni);
    GConfig->SetFloat(TEXT("NEXORA.Mobile"), TEXT("HudButtonScale"), HudButtonScale, GGameIni);
    GConfig->SetInt(TEXT("NEXORA.Mobile"), TEXT("GraphicsQuality"), GraphicsQuality, GGameIni);
    GConfig->Flush(false, GGameIni);
}
