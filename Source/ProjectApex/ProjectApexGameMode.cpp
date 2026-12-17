// Copyright Epic Games, Inc. All Rights Reserved.

#include "ProjectApexGameMode.h"
#include "ProjectApexPawn.h"
#include "ProjectApexHud.h"

AProjectApexGameMode::AProjectApexGameMode()
{
	DefaultPawnClass = AProjectApexPawn::StaticClass();
	HUDClass = AProjectApexHud::StaticClass();
}
