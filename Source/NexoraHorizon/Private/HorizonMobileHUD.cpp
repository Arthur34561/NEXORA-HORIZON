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

#if PLATFORM_ANDROID
    GraphicsQuality = 0;
    ViewDistanceQuality = 0;
    ShadowQuality = 0;
    FpsLimit = 30;
#else
    if (UGameUserSettings* UserSettings = UGameUserSettings::GetGameUserSettings())
    {
        GraphicsQuality = FMath::Clamp(UserSettings->GetOverallScalabilityLevel(), 0, 2);
    }
#endif
    LoadSavedSettings();
    if (UGameUserSettings* UserSettings = UGameUserSettings::GetGameUserSettings())
    {
        UserSettings->SetOverallScalabilityLevel(GraphicsQuality);
        UserSettings->ApplySettings(false);
    }
    ApplyPerformanceSettings();
    SettingsButton = AddActionButton(Canvas, TEXT("Settings"), FText::FromString(TEXT("SETTINGS")), FVector2D(-24.0f, 24.0f));
    SensitivityDownButton = AddActionButton(Canvas, TEXT("SensitivityDown"), FText::FromString(TEXT("SENS -")), FVector2D(-24.0f, 94.0f));
    SensitivityUpButton = AddActionButton(Canvas, TEXT("SensitivityUp"), FText::FromString(TEXT("SENS +")), FVector2D(-148.0f, 94.0f));
    HudScaleDownButton = AddActionButton(Canvas, TEXT("HudScaleDown"), FText::FromString(TEXT("HUD -")), FVector2D(-24.0f, 164.0f));
    HudScaleUpButton = AddActionButton(Canvas, TEXT("HudScaleUp"), FText::FromString(TEXT("HUD +")), FVector2D(-148.0f, 164.0f));
    GraphicsButton = AddActionButton(Canvas, TEXT("Graphics"), FText::FromString(TEXT("GFX: MED")), FVector2D(-24.0f, 234.0f));
    DistanceButton = AddActionButton(Canvas, TEXT("Distance"), FText::FromString(TEXT("DIST: MED")), FVector2D(-24.0f, 304.0f));
    ShadowsButton = AddActionButton(Canvas, TEXT("Shadows"), FText::FromString(TEXT("SHADOW: MED")), FVector2D(-24.0f, 374.0f));
    FpsButton = AddActionButton(Canvas, TEXT("FPS"), FText::FromString(TEXT("FPS: 45")), FVector2D(-24.0f, 444.0f));
    AutoPerformanceButton = AddActionButton(Canvas, TEXT("AutoPerformance"), FText::FromString(TEXT("AUTO: ON")), FVector2D(-24.0f, 514.0f));
    SettingsStatusText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SettingsStatus"));
    SettingsStatusText->SetColorAndOpacity(FSlateColor(FLinearColor(0.25f, 0.78f, 1.0f, 1.0f)));
    if (UCanvasPanelSlot* StatusSlot = Canvas->AddChildToCanvas(SettingsStatusText))
    {
        StatusSlot->SetAnchors(FAnchors(1.0f, 0.0f));
        StatusSlot->SetAlignment(FVector2D(1.0f, 0.0f));
        StatusSlot->SetPosition(FVector2D(-24.0f, 584.0f));
        StatusSlot->SetSize(FVector2D(270.0f, 36.0f));
    }
    ApplyHudButtonScale();
    RefreshSettingsUI();
}

void UHorizonMobileHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    UpdateAdaptivePerformance(InDeltaTime);
    APawn* CurrentPawn = GetOwningPlayerPawn();
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(CurrentPawn))
    {
        Character->SetCameraSensitivity(CameraSensitivity);
    }
    else if (AHorizonVehiclePawn* Vehicle = Cast<AHorizonVehiclePawn>(CurrentPawn))
    {
        Vehicle->SetCameraSensitivity(CameraSensitivity);
    }
    const bool bInVehicle = Cast<AHorizonVehiclePawn>(CurrentPawn) != nullptr;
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
    if (DistanceButton) DistanceButton->SetVisibility(MenuVisibility);
    if (ShadowsButton) ShadowsButton->SetVisibility(MenuVisibility);
    if (FpsButton) FpsButton->SetVisibility(MenuVisibility);
    if (AutoPerformanceButton) AutoPerformanceButton->SetVisibility(MenuVisibility);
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
    else if (Name == TEXT("Distance")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnDistanceClicked);
    else if (Name == TEXT("Shadows")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnShadowsClicked);
    else if (Name == TEXT("FPS")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnFpsClicked);
    else if (Name == TEXT("AutoPerformance")) Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnAutoPerformanceClicked);
    if (UCanvasPanelSlot* Slot = Canvas->AddChildToCanvas(Button))
    {
        const bool bSettingsControl = Name == TEXT("Settings") || Name == TEXT("SensitivityDown") || Name == TEXT("SensitivityUp") || Name == TEXT("HudScaleDown") || Name == TEXT("HudScaleUp") || Name == TEXT("Graphics") || Name == TEXT("Distance") || Name == TEXT("Shadows") || Name == TEXT("FPS") || Name == TEXT("AutoPerformance");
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
    ApplyPerformanceSettings();
    SaveSettings();
    RefreshSettingsUI();
}


void UHorizonMobileHUD::OnDistanceClicked()
{
    ViewDistanceQuality = (ViewDistanceQuality + 1) % 3;
    ApplyPerformanceSettings();
    SaveSettings();
    RefreshSettingsUI();
}

void UHorizonMobileHUD::OnShadowsClicked()
{
    ShadowQuality = (ShadowQuality + 1) % 3;
    ApplyPerformanceSettings();
    SaveSettings();
    RefreshSettingsUI();
}

void UHorizonMobileHUD::OnFpsClicked()
{
    FpsLimit = FpsLimit == 30 ? 45 : (FpsLimit == 45 ? 60 : 30);
    ApplyPerformanceSettings();
    SaveSettings();
    RefreshSettingsUI();
}

void UHorizonMobileHUD::OnAutoPerformanceClicked()
{
    bAutoPerformanceEnabled = !bAutoPerformanceEnabled;
    LowPerformanceDuration = 0.0f;
    HighPerformanceDuration = 0.0f;
    SaveSettings();
    RefreshSettingsUI();
}

void UHorizonMobileHUD::UpdateAdaptivePerformance(float InDeltaTime)
{
    if (!bAutoPerformanceEnabled || InDeltaTime <= 0.0f || InDeltaTime > 0.25f)
    {
        return;
    }

    PerformanceDeltaSum += InDeltaTime;
    ++PerformanceFrameCount;
    PerformanceSampleTime += InDeltaTime;
    if (PerformanceSampleTime < 1.0f || PerformanceFrameCount <= 0)
    {
        return;
    }

    const float AverageFPS = static_cast<float>(PerformanceFrameCount) / PerformanceDeltaSum;
    const float SampleDuration = PerformanceSampleTime;
    PerformanceSampleTime = 0.0f;
    PerformanceDeltaSum = 0.0f;
    PerformanceFrameCount = 0;

    if (AverageFPS < static_cast<float>(FpsLimit) * 0.80f)
    {
        LowPerformanceDuration += SampleDuration;
        HighPerformanceDuration = 0.0f;
    }
    else if (AverageFPS > static_cast<float>(FpsLimit) * 0.92f)
    {
        HighPerformanceDuration += SampleDuration;
        LowPerformanceDuration = 0.0f;
    }
    else
    {
        LowPerformanceDuration = 0.0f;
        HighPerformanceDuration = 0.0f;
    }

    bool bSettingsChanged = false;
    if (LowPerformanceDuration >= 8.0f)
    {
        GraphicsQuality = FMath::Max(0, GraphicsQuality - 1);
        ViewDistanceQuality = FMath::Max(0, ViewDistanceQuality - 1);
        ShadowQuality = FMath::Max(0, ShadowQuality - 1);
        LowPerformanceDuration = 0.0f;
        HighPerformanceDuration = 0.0f;
        bSettingsChanged = true;
    }
    else if (HighPerformanceDuration >= 25.0f)
    {
        GraphicsQuality = FMath::Min(2, GraphicsQuality + 1);
        ViewDistanceQuality = FMath::Min(2, ViewDistanceQuality + 1);
        ShadowQuality = FMath::Min(2, ShadowQuality + 1);
        LowPerformanceDuration = 0.0f;
        HighPerformanceDuration = 0.0f;
        bSettingsChanged = true;
    }

    if (bSettingsChanged)
    {
        ApplyPerformanceSettings();
        SaveSettings();
        RefreshSettingsUI();
    }
}

void UHorizonMobileHUD::ApplyPerformanceSettings()
{
    if (UGameUserSettings* UserSettings = UGameUserSettings::GetGameUserSettings())
    {
        UserSettings->SetOverallScalabilityLevel(GraphicsQuality);
        UserSettings->SetViewDistanceQuality(ViewDistanceQuality);
        UserSettings->SetShadowQuality(ShadowQuality);
        UserSettings->SetFrameRateLimit(static_cast<float>(FpsLimit));
        UserSettings->ApplySettings(false);
        UserSettings->SaveSettings();
    }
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
    const TCHAR* DistanceLabel = ViewDistanceQuality == 0 ? TEXT("LOW") : (ViewDistanceQuality == 1 ? TEXT("MED") : TEXT("HIGH"));
    const TCHAR* ShadowLabel = ShadowQuality == 0 ? TEXT("LOW") : (ShadowQuality == 1 ? TEXT("MED") : TEXT("HIGH"));
    auto SetButtonLabel = [](UButton* Button, const FString& Label)
    {
        if (Button)
        {
            if (UTextBlock* Text = Cast<UTextBlock>(Button->GetChildAt(0)))
            {
                Text->SetText(FText::FromString(Label));
            }
        }
    };
    SetButtonLabel(DistanceButton, FString::Printf(TEXT("DIST: %s"), DistanceLabel));
    SetButtonLabel(ShadowsButton, FString::Printf(TEXT("SHADOW: %s"), ShadowLabel));
    SetButtonLabel(FpsButton, FString::Printf(TEXT("FPS: %d"), FpsLimit));
    SetButtonLabel(AutoPerformanceButton, bAutoPerformanceEnabled ? TEXT("AUTO: ON") : TEXT("AUTO: OFF"));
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

    GConfig->GetFloat(TEXT("NEXORA.Mobile"), TEXT("CameraSensitivity"), CameraSensitivity, GGameUserSettingsIni);
    GConfig->GetFloat(TEXT("NEXORA.Mobile"), TEXT("HudButtonScale"), HudButtonScale, GGameUserSettingsIni);
    GConfig->GetInt(TEXT("NEXORA.Mobile"), TEXT("GraphicsQuality"), GraphicsQuality, GGameUserSettingsIni);
    GConfig->GetInt(TEXT("NEXORA.Mobile"), TEXT("ViewDistanceQuality"), ViewDistanceQuality, GGameUserSettingsIni);
    GConfig->GetInt(TEXT("NEXORA.Mobile"), TEXT("ShadowQuality"), ShadowQuality, GGameUserSettingsIni);
    GConfig->GetInt(TEXT("NEXORA.Mobile"), TEXT("FpsLimit"), FpsLimit, GGameUserSettingsIni);
    GConfig->GetBool(TEXT("NEXORA.Mobile"), TEXT("AutoPerformanceEnabled"), bAutoPerformanceEnabled, GGameUserSettingsIni);

    CameraSensitivity = FMath::Clamp(CameraSensitivity, 0.2f, 2.0f);
    HudButtonScale = FMath::Clamp(HudButtonScale, 0.7f, 1.4f);
    GraphicsQuality = FMath::Clamp(GraphicsQuality, 0, 2);
    ViewDistanceQuality = FMath::Clamp(ViewDistanceQuality, 0, 2);
    ShadowQuality = FMath::Clamp(ShadowQuality, 0, 2);
    FpsLimit = (FpsLimit == 30 || FpsLimit == 45 || FpsLimit == 60) ? FpsLimit : 45;
}

void UHorizonMobileHUD::SaveSettings()
{
    if (!GConfig) return;

    GConfig->SetFloat(TEXT("NEXORA.Mobile"), TEXT("CameraSensitivity"), CameraSensitivity, GGameUserSettingsIni);
    GConfig->SetFloat(TEXT("NEXORA.Mobile"), TEXT("HudButtonScale"), HudButtonScale, GGameUserSettingsIni);
    GConfig->SetInt(TEXT("NEXORA.Mobile"), TEXT("GraphicsQuality"), GraphicsQuality, GGameUserSettingsIni);
    GConfig->SetInt(TEXT("NEXORA.Mobile"), TEXT("ViewDistanceQuality"), ViewDistanceQuality, GGameUserSettingsIni);
    GConfig->SetInt(TEXT("NEXORA.Mobile"), TEXT("ShadowQuality"), ShadowQuality, GGameUserSettingsIni);
    GConfig->SetInt(TEXT("NEXORA.Mobile"), TEXT("FpsLimit"), FpsLimit, GGameUserSettingsIni);
    GConfig->SetBool(TEXT("NEXORA.Mobile"), TEXT("AutoPerformanceEnabled"), bAutoPerformanceEnabled, GGameUserSettingsIni);
    GConfig->Flush(false, GGameUserSettingsIni);
}
