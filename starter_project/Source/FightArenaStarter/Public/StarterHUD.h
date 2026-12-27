#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "StarterHUD.generated.h"

UCLASS()
class FIGHTARENASTARTER_API AStarterHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};