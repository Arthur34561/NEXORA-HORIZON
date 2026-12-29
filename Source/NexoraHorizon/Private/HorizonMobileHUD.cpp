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
    if (!Canvas)
    {
        return;
    }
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

    AddActionButton(Canvas, TEXT("Jump"), FText::FromString(TEXT("JUMP")), FVector2D(-24.0f, -24.0f));
    AddActionButton(Canvas, TEXT("Sprint"), FText::FromString(TEXT("RUN")), FVector2D(-148.0f, -24.0f));
    AddActionButton(Canvas, TEXT("Camera"), FText::FromString(TEXT("CAM")), FVector2D(-24.0f, -92.0f));
    AddActionButton(Canvas, TEXT("Interact"), FText::FromString(TEXT("USE")), FVector2D(-148.0f, -92.0f));
}

void UHorizonMobileHUD::AddActionButton(UCanvasPanel* Canvas, FName Name, const FText& Label, const FVector2D& Position)
{
    if (!Canvas)
    {
        return;
    }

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
    else if (Name == TEXT("Camera"))
    {
        Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnCameraClicked);
    }
    else if (Name == TEXT("Interact"))
    {
        Button->OnClicked.AddDynamic(this, &UHorizonMobileHUD::OnInteractClicked);
    }

    if (UCanvasPanelSlot* Slot = Canvas->AddChildToCanvas(Button))
    {
        Slot->SetAnchors(FAnchors(1.0f, 1.0f));
        Slot->SetAlignment(FVector2D(1.0f, 1.0f));
        Slot->SetPosition(Position);
        Slot->SetSize(FVector2D(112.0f, 58.0f));
    }
}

void UHorizonMobileHUD::OnJumpPressed()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn()))
    {
        Character->MobileJumpPressed();
    }
}

void UHorizonMobileHUD::OnJumpReleased()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn()))
    {
        Character->MobileJumpReleased();
    }
}

void UHorizonMobileHUD::OnSprintPressed()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn()))
    {
        Character->MobileSprintPressed();
    }
}

void UHorizonMobileHUD::OnSprintReleased()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn()))
    {
        Character->MobileSprintReleased();
    }
}

void UHorizonMobileHUD::OnCameraClicked()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn()))
    {
        Character->MobileToggleCamera();
    }
}

void UHorizonMobileHUD::OnInteractClicked()
{
    if (AHorizonCharacter* Character = Cast<AHorizonCharacter>(GetOwningPlayerPawn()))
    {
        Character->MobileInteract();
    }
}
