#include "HorizonMobileHUD.h"
#include "HorizonCharacter.h"
#include "HorizonVehiclePawn.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"

void UHorizonMobileHUD::NativeConstruct()
{
    Super::NativeConstruct();
    UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("MobileRoot"));
    if (!Canvas) return;
    WidgetTree->RootWidget = Canvas;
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
    if (UCanvasPanelSlot* Slot = Canvas->AddChildToCanvas(Button))
    {
        Slot->SetAnchors(FAnchors(1.0f, 1.0f));
        Slot->SetAlignment(FVector2D(1.0f, 1.0f));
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
