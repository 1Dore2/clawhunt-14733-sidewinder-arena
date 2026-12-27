#include "FightPlayerController.h"

#include "InputCoreTypes.h"

AFightPlayerController::AFightPlayerController()
{
    bShowMouseCursor = false;
    bEnableClickEvents = false;
    bEnableMouseOverEvents = false;
    bEnableTouchEvents = false;
}

void AFightPlayerController::BeginPlay()
{
    Super::BeginPlay();
    FInputModeGameOnly InputMode;
    InputMode.SetConsumeCaptureMouseDown(true);
    SetInputMode(InputMode);
    bShowMouseCursor = false;
}

void AFightPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (!InputComponent)
    {
        return;
    }

    InputComponent->BindKey(EKeys::A, IE_Pressed, this, &AFightPlayerController::OnLeftPressed);
    InputComponent->BindKey(EKeys::Left, IE_Pressed, this, &AFightPlayerController::OnLeftPressed);
    InputComponent->BindKey(EKeys::A, IE_Released, this, &AFightPlayerController::OnLeftReleased);
    InputComponent->BindKey(EKeys::Left, IE_Released, this, &AFightPlayerController::OnLeftReleased);

    InputComponent->BindKey(EKeys::D, IE_Pressed, this, &AFightPlayerController::OnRightPressed);
    InputComponent->BindKey(EKeys::Right, IE_Pressed, this, &AFightPlayerController::OnRightPressed);
    InputComponent->BindKey(EKeys::D, IE_Released, this, &AFightPlayerController::OnRightReleased);
    InputComponent->BindKey(EKeys::Right, IE_Released, this, &AFightPlayerController::OnRightReleased);

    InputComponent->BindKey(EKeys::S, IE_Pressed, this, &AFightPlayerController::OnGuardPressed);
    InputComponent->BindKey(EKeys::Down, IE_Pressed, this, &AFightPlayerController::OnGuardPressed);
    InputComponent->BindKey(EKeys::S, IE_Released, this, &AFightPlayerController::OnGuardReleased);
    InputComponent->BindKey(EKeys::Down, IE_Released, this, &AFightPlayerController::OnGuardReleased);

    InputComponent->BindKey(EKeys::W, IE_Pressed, this, &AFightPlayerController::OnJumpPressed);
    InputComponent->BindKey(EKeys::Up, IE_Pressed, this, &AFightPlayerController::OnJumpPressed);
    InputComponent->BindKey(EKeys::J, IE_Pressed, this, &AFightPlayerController::OnLightPressed);
    InputComponent->BindKey(EKeys::K, IE_Pressed, this, &AFightPlayerController::OnHeavyPressed);
    InputComponent->BindKey(EKeys::L, IE_Pressed, this, &AFightPlayerController::OnSpecialPressed);
    InputComponent->BindKey(EKeys::U, IE_Pressed, this, &AFightPlayerController::OnThrowPressed);

    InputComponent->BindKey(EKeys::Enter, IE_Pressed, this, &AFightPlayerController::OnConfirmPressed);
    InputComponent->BindKey(EKeys::SpaceBar, IE_Pressed, this, &AFightPlayerController::OnConfirmPressed);
    InputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &AFightPlayerController::OnBackPressed);

    InputComponent->BindKey(EKeys::Q, IE_Pressed, this, &AFightPlayerController::OnOppLeftPressed);
    InputComponent->BindKey(EKeys::E, IE_Pressed, this, &AFightPlayerController::OnOppRightPressed);
    InputComponent->BindKey(EKeys::One, IE_Pressed, this, &AFightPlayerController::OnDifficulty1Pressed);
    InputComponent->BindKey(EKeys::Two, IE_Pressed, this, &AFightPlayerController::OnDifficulty2Pressed);
    InputComponent->BindKey(EKeys::Three, IE_Pressed, this, &AFightPlayerController::OnDifficulty3Pressed);
}

void AFightPlayerController::Queue(FightApp::Button Button)
{
    PressedMask |= (1u << static_cast<uint32>(Button));
}

bool AFightPlayerController::ConsumePress(FightApp::Button Button)
{
    const uint32 Bit = (1u << static_cast<uint32>(Button));
    const bool bWasPressed = (PressedMask & Bit) != 0;
    PressedMask &= ~Bit;
    return bWasPressed;
}

void AFightPlayerController::OnLeftPressed()
{
    bHeldLeft = true;
    Queue(FightApp::Button::MenuLeft);
}

void AFightPlayerController::OnLeftReleased()
{
    bHeldLeft = false;
}

void AFightPlayerController::OnRightPressed()
{
    bHeldRight = true;
    Queue(FightApp::Button::MenuRight);
}

void AFightPlayerController::OnRightReleased()
{
    bHeldRight = false;
}

void AFightPlayerController::OnGuardPressed()
{
    bHeldGuard = true;
}

void AFightPlayerController::OnGuardReleased()
{
    bHeldGuard = false;
}

void AFightPlayerController::OnJumpPressed()
{
    Queue(FightApp::Button::Jump);
}

void AFightPlayerController::OnLightPressed()
{
    Queue(FightApp::Button::Light);
}

void AFightPlayerController::OnHeavyPressed()
{
    Queue(FightApp::Button::Heavy);
}

void AFightPlayerController::OnSpecialPressed()
{
    Queue(FightApp::Button::Special);
}

void AFightPlayerController::OnThrowPressed()
{
    Queue(FightApp::Button::Throw);
}

void AFightPlayerController::OnConfirmPressed()
{
    Queue(FightApp::Button::Confirm);
}

void AFightPlayerController::OnBackPressed()
{
    Queue(FightApp::Button::Back);
}

void AFightPlayerController::OnOppLeftPressed()
{
    Queue(FightApp::Button::OppLeft);
}

void AFightPlayerController::OnOppRightPressed()
{
    Queue(FightApp::Button::OppRight);
}

void AFightPlayerController::OnDifficulty1Pressed()
{
    Queue(FightApp::Button::Difficulty1);
}

void AFightPlayerController::OnDifficulty2Pressed()
{
    Queue(FightApp::Button::Difficulty2);
}

void AFightPlayerController::OnDifficulty3Pressed()
{
    Queue(FightApp::Button::Difficulty3);
}
