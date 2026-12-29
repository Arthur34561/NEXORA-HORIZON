#include "HorizonMobileHUD.h"

#include "HorizonCharacter.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"

void UHorizonMobileHUD::NativeConstruct()
{
    Super::NativeConstruct();

    UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("MobileRoot"));
    WidgetTree->RootWidget = Canvas;

    UTextBlock* Brand = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Brand"));
    Brand->SetText(FText::FromString(TEXT("NEXORA  |  HORIZON")));
    if (UCanvasPanelSlot* BrandSlot = Canvas->AddChildToCanvas(Brand))
    {
        BrandSlot->SetAnchors(FAnchors(0.0f, 0.0f));
        BrandSlot->SetPosition(FVector2D(28.0f, 24.0f));
        BrandSlot->SetSize(FVector2D(320.0f, 44.0f));
    }

    AddActionButton(Canvas, TEXT("Jump"), FText::FromString(TEXT("JUMP")), FVector2D(-28.0f, -28.0f), FVector2D(112.0f, 58.0f), FSimpleDelegate::CreateUObject(this, &UHorizonMobileHUD::OnJumpPressed), FSimpleDelegate::CreateUObject(this, &UHorizonMobileHUD::OnJumpReleased));
    AddActionButton(Canvas, TEXT("Sprint"), FText::FromString(TEXT("RUN")), FVector2D(-150.0f, -28.0f), FVector2D(112.0f, 58.0f), FSimpleDelegate::CreateUObject(this, &UHorizonMobileHUD::OnSprintPressed), FSimpleDelegate::CreateUObject(this, &UHorizonMobileHUD::OnSprintReleased));
    AddActionButton(Canvas, TEXT("Camera"), FText::FromString(TEXT("CAM")), FVector2D(-28.0f, -96.0f), FVector2D(112.0f, 58.0f), FSimpleDelegate(), FSimpleDelegate(), FSimpleDelegate::CreateUObject(this, &UHorizonMobileHUD::OnCameraClicked));
    AddActionButton(Canvas, TEXT("Interact"), FText::FromString(TEXT("USE")), FVector2D(-150.0f, -96.0f), FVector2D(112.0f, 58.0f), FSimpleDelegate(), FSimpleDelegate(), FSimpleDelegate::CreateUObject(this, &UHorizonMobileHUD::OnInteractClicked));
}

void UHorizonMobileHUD::AddActionButton(UCanvasPanel* Canvas, const FName& Name, const FText& Label, const FVector2D& Position, const FVector2D& Size, FSimpleDelegate Pressed, FSimpleDelegate Released, FSimpleDelegate Clicked)
{
    if (!Canvas)
    {
        return;
    }

    UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), Name);
    UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Text->SetText(Label);
    Button->AddChild(Text);

    if (Pressed.IsBound())
    {
        Button->OnPressed.AddLambda([Pressed]() { Pressed.ExecuteIfBound(); });
    }
    if (Released.IsBound())
    {
        Button->OnReleased.AddLambda([Released]() { Released.ExecuteIfBound(); });
    }
    if (Clicked.IsBound())
    {
        Button->OnClicked.AddLambda([Clicked]() { Clicked.ExecuteIfBound(); });
    }

    if (UCanvasPanelSlot* Slot = Canvas->AddChildToCanvas(Button))
    {
        Slot->SetAnchors(FAnchors(1.0f, 1.0f));
        Slot->SetAlignment(FVector2D(1.0f, 1.0f));
        Slot->SetPosition(Position);
        Slot->SetSize(Size);
    }
}

void UHorizonMobileHUD::OnJumpPressed()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) Character->MobileJumpPressed();
}
void UHorizonMobileHUD::OnJumpReleased()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) Character->MobileJumpReleased();
}
void UHorizonMobileHUD::OnSprintPressed()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) Character->MobileSprintPressed();
}
void UHorizonMobileHUD::OnSprintReleased()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) Character->MobileSprintReleased();
}
void UHorizonMobileHUD::OnCameraClicked()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) Character->MobileToggleCamera();
}
void UHorizonMobileHUD::OnInteractClicked()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn())) Character->MobileInteract();
}
