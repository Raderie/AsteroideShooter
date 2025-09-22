// Copyright Epic Games, Inc. All Rights Reserved.


#include "AsteroideGamePlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "AsteroideGame.h"
#include "Widgets/Input/SVirtualJoystick.h"

void AAsteroideGamePlayerController::BeginPlay()
{
	Super::BeginPlay();

	// only spawn touch controls on local player controllers
	if (SVirtualJoystick::ShouldDisplayTouchInterface() && IsLocalPlayerController())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogAsteroideGame, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
}

void AAsteroideGamePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	PawnMappingContext = NewObject<UInputMappingContext>(this);

	MoveAction = NewObject<UInputAction>(this);
	MoveAction->ValueType = EInputActionValueType::Axis2D;
	PawnMappingContext->MapKey(MoveAction, EKeys::W);
	FEnhancedActionKeyMapping& Mapping = PawnMappingContext->MapKey(MoveAction, EKeys::S);
	UInputModifierNegate* Negate = NewObject<UInputModifierNegate>(this);
	Mapping.Modifiers.Add(Negate);

	RotateAction = NewObject<UInputAction>(this);
	RotateAction->ValueType = EInputActionValueType::Axis2D;
	PawnMappingContext->MapKey(RotateAction, EKeys::D);
	FEnhancedActionKeyMapping& MappingR = PawnMappingContext->MapKey(RotateAction, EKeys::A);
	UInputModifierNegate* NegateR = NewObject<UInputModifierNegate>(this);
	MappingR.Modifiers.Add(NegateR);

	ShootAction = NewObject<UInputAction>(this);
	PawnMappingContext->MapKey(ShootAction, EKeys::SpaceBar);

	
}
