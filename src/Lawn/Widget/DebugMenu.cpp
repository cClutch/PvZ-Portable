/*
 * Copyright (C) 2026 Zhou Qiankang <wszqkzqk@qq.com>
 *
 * SPDX-License-Identifier: LGPL-3.0-or-later
 *
 * This file is part of PvZ-Portable.
 *
 * PvZ-Portable is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * PvZ-Portable is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with PvZ-Portable. If not, see <https://www.gnu.org/licenses/>.
 */

#include "DebugMenu.h"

#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../../SexyAppFramework/graphics/Graphics.h"
#include "../../SexyAppFramework/widget/WidgetManager.h"
#include <algorithm>

using namespace Sexy;

namespace
{
constexpr int DEBUG_MENU_X = 12;
constexpr int DEBUG_MENU_Y = 12;
constexpr int DEBUG_MENU_WIDTH = 372;
constexpr int DEBUG_MENU_HEIGHT = 496;
constexpr int DEBUG_MENU_BUTTON_X = 24;
constexpr int DEBUG_MENU_BUTTON_WIDTH = 336;
constexpr int DEBUG_MENU_BUTTON_HEIGHT = 28;
constexpr int DEBUG_MENU_BUTTON_GAP = 4;
constexpr int DEBUG_MENU_ACTION_Y = 256;
constexpr int DEBUG_MENU_ACTION_COUNT = 7;
constexpr int DEBUG_MENU_SELECTOR_Y = 70;
constexpr int DEBUG_MENU_GRID_Y = 124;
constexpr int DEBUG_MENU_SPAWN_Y = 160;
constexpr int DEBUG_MENU_RATE_Y = 220;
constexpr int FIRE_RATE_STEP = 5;
constexpr int MIN_FIRE_INTERVAL = 15;
constexpr int MAX_FIRE_INTERVAL = 600;

enum DebugAction
{
	ACTION_SEED_PREVIOUS,
	ACTION_SEED_NEXT,
	ACTION_COLUMN_PREVIOUS,
	ACTION_COLUMN_NEXT,
	ACTION_ROW_PREVIOUS,
	ACTION_ROW_NEXT,
	ACTION_SPAWN_PLANT,
	ACTION_RATE_SLOWER,
	ACTION_RATE_FASTER,
	ACTION_ADD_SUN,
	ACTION_SPAWN_ZOMBIE,
	ACTION_ADVANCE_WAVE,
	ACTION_REMOVE_ZOMBIES,
	ACTION_TOGGLE_PAUSE,
	ACTION_REMOVE_PLANT,
	ACTION_CLOSE
};

const char* GetActionLabel(int theAction, const Board* theBoard)
{
	switch (theAction)
	{
	case ACTION_ADD_SUN: return "Add 500 Sun";
	case ACTION_SPAWN_ZOMBIE: return "Spawn Normal Zombie";
	case ACTION_ADVANCE_WAVE: return "Advance Wave";
	case ACTION_REMOVE_ZOMBIES: return "Remove All Zombies";
	case ACTION_TOGGLE_PAUSE: return theBoard && theBoard->mPaused ? "Resume Game" : "Pause Game";
	case ACTION_REMOVE_PLANT: return "Remove Plants at Selected Plot";
	case ACTION_CLOSE: return "Close Debug Menu";
	default: return "";
	}
}

bool IsActiveLevel(const LawnApp* theApp, const Board* theBoard)
{
	return theApp->mGameScene == GameScenes::SCENE_PLAYING && !theBoard->mLevelComplete;
}
}

DebugMenu::DebugMenu(LawnApp* theApp)
	: mApp(theApp), mIsOpen(false), mPressedAction(-1), mSelectedSeed(SeedType::SEED_PEASHOOTER), mGridColumn(0), mGridRow(0)
{
	mHasTransparencies = true;
	mWantsFocus = false;
	Resize(0, 0, mApp->mWidth, mApp->mHeight);
}

void DebugMenu::Open()
{
	if (mIsOpen || mApp->mWidgetManager == nullptr)
		return;

	Resize(0, 0, mApp->mWidth, mApp->mHeight);
	mApp->mWidgetManager->AddWidget(this);
	mApp->mWidgetManager->BringToFront(this);
	mIsOpen = true;
}

void DebugMenu::Close()
{
	if (!mIsOpen || mApp->mWidgetManager == nullptr)
		return;

	mApp->mWidgetManager->RemoveWidget(this);
	mIsOpen = false;
	mPressedAction = -1;
}

void DebugMenu::Draw(Graphics* g)
{
	GraphicsStateGuard aGuard(*g);

	g->SetColor(Color(20, 25, 30, 238));
	g->FillRect(DEBUG_MENU_X, DEBUG_MENU_Y, DEBUG_MENU_WIDTH, DEBUG_MENU_HEIGHT);
	g->SetColor(Color(190, 210, 170));
	g->DrawRect(DEBUG_MENU_X, DEBUG_MENU_Y, DEBUG_MENU_WIDTH, DEBUG_MENU_HEIGHT);

	g->SetFont(FONT_DWARVENTODCRAFT12);
	g->SetColor(Color::White);
	g->DrawString("DEBUG MENU  (F1)", DEBUG_MENU_X + 12, DEBUG_MENU_Y + 24);
	g->SetColor(Color(200, 200, 200));
	g->DrawString("Choose a plant and exact plot before spawning.", DEBUG_MENU_X + 12, DEBUG_MENU_Y + 45);

	auto DrawButton = [g](int theX, int theY, int theWidth, const std::string& theLabel)
	{
		g->SetColor(Color(65, 75, 58, 245));
		g->FillRect(theX, theY, theWidth, DEBUG_MENU_BUTTON_HEIGHT);
		g->SetColor(Color(150, 170, 125));
		g->DrawRect(theX, theY, theWidth, DEBUG_MENU_BUTTON_HEIGHT);
		g->SetColor(Color::White);
		g->DrawString(theLabel, theX + 8, theY + 20);
	};

	DrawButton(24, DEBUG_MENU_SELECTOR_Y, 30, "<");
	DrawButton(58, DEBUG_MENU_SELECTOR_Y, 268, Plant::GetNameString(static_cast<SeedType>(mSelectedSeed)));
	DrawButton(330, DEBUG_MENU_SELECTOR_Y, 30, ">");

	g->SetColor(Color(220, 220, 220));
	g->DrawString("Selected plot (column / row)", DEBUG_MENU_X + 12, DEBUG_MENU_Y + 117);
	g->SetColor(Color(65, 75, 58, 245));
	g->FillRect(24, DEBUG_MENU_GRID_Y, 336, DEBUG_MENU_BUTTON_HEIGHT);
	g->SetColor(Color(150, 170, 125));
	g->DrawRect(24, DEBUG_MENU_GRID_Y, 336, DEBUG_MENU_BUTTON_HEIGHT);
	g->SetColor(Color::White);
	g->DrawString("Column", 31, DEBUG_MENU_GRID_Y + 20);
	g->DrawString("Row", 202, DEBUG_MENU_GRID_Y + 20);
	DrawButton(88, DEBUG_MENU_GRID_Y, 28, "-");
	DrawButton(120, DEBUG_MENU_GRID_Y, 38, std::to_string(mGridColumn + 1));
	DrawButton(162, DEBUG_MENU_GRID_Y, 28, "+");
	DrawButton(246, DEBUG_MENU_GRID_Y, 28, "-");
	DrawButton(278, DEBUG_MENU_GRID_Y, 38, std::to_string(mGridRow + 1));
	DrawButton(320, DEBUG_MENU_GRID_Y, 28, "+");

	DrawButton(DEBUG_MENU_BUTTON_X, DEBUG_MENU_SPAWN_Y, DEBUG_MENU_BUTTON_WIDTH, "Spawn Selected Plant at Plot");

	g->SetColor(Color(220, 220, 220));
	std::string aFireRateText = "Selected plot: no shooting plant";
	if (mApp->mBoard != nullptr)
	{
		PlantsOnLawn aPlants;
		mApp->mBoard->GetPlantsOnLawn(mGridColumn, mGridRow, &aPlants);
		Plant* aPlant = aPlants.mNormalPlant ? aPlants.mNormalPlant : aPlants.mFlyingPlant;
		if (aPlant != nullptr && aPlant->mSubclass == PlantSubClass::SUBCLASS_SHOOTER)
			aFireRateText = "Fire interval: " + std::to_string(aPlant->mLaunchRate) + " frames";
	}
	g->DrawString(aFireRateText, DEBUG_MENU_X + 12, DEBUG_MENU_Y + 204);
	DrawButton(24, DEBUG_MENU_RATE_Y, 164, "Slower (+5 frames)");
	DrawButton(196, DEBUG_MENU_RATE_Y, 164, "Faster (-5 frames)");

	for (int anAction = 0; anAction < DEBUG_MENU_ACTION_COUNT; anAction++)
	{
		int aButtonY = DEBUG_MENU_ACTION_Y + anAction * (DEBUG_MENU_BUTTON_HEIGHT + DEBUG_MENU_BUTTON_GAP);
		DrawButton(DEBUG_MENU_BUTTON_X, aButtonY, DEBUG_MENU_BUTTON_WIDTH,
			GetActionLabel(ACTION_ADD_SUN + anAction, mApp->mBoard));
	}

	g->SetColor(Color(255, 220, 130));
	g->DrawString(mStatus, DEBUG_MENU_X + 12, DEBUG_MENU_Y + DEBUG_MENU_HEIGHT - 4);
}

int DebugMenu::GetActionAt(int theX, int theY) const
{
	if (theY >= DEBUG_MENU_SELECTOR_Y && theY < DEBUG_MENU_SELECTOR_Y + DEBUG_MENU_BUTTON_HEIGHT)
	{
		if (theX >= 24 && theX < 54) return ACTION_SEED_PREVIOUS;
		if (theX >= 330 && theX < 360) return ACTION_SEED_NEXT;
	}
	if (theY >= DEBUG_MENU_GRID_Y && theY < DEBUG_MENU_GRID_Y + DEBUG_MENU_BUTTON_HEIGHT)
	{
		if (theX >= 88 && theX < 116) return ACTION_COLUMN_PREVIOUS;
		if (theX >= 162 && theX < 190) return ACTION_COLUMN_NEXT;
		if (theX >= 246 && theX < 274) return ACTION_ROW_PREVIOUS;
		if (theX >= 320 && theX < 348) return ACTION_ROW_NEXT;
	}
	if (theY >= DEBUG_MENU_SPAWN_Y && theY < DEBUG_MENU_SPAWN_Y + DEBUG_MENU_BUTTON_HEIGHT &&
		theX >= DEBUG_MENU_BUTTON_X && theX < DEBUG_MENU_BUTTON_X + DEBUG_MENU_BUTTON_WIDTH)
		return ACTION_SPAWN_PLANT;
	if (theY >= DEBUG_MENU_RATE_Y && theY < DEBUG_MENU_RATE_Y + DEBUG_MENU_BUTTON_HEIGHT)
	{
		if (theX >= 24 && theX < 188) return ACTION_RATE_SLOWER;
		if (theX >= 196 && theX < 360) return ACTION_RATE_FASTER;
	}
	for (int anAction = 0; anAction < DEBUG_MENU_ACTION_COUNT; anAction++)
	{
		int aButtonY = DEBUG_MENU_ACTION_Y + anAction * (DEBUG_MENU_BUTTON_HEIGHT + DEBUG_MENU_BUTTON_GAP);
		if (theX >= DEBUG_MENU_BUTTON_X && theX < DEBUG_MENU_BUTTON_X + DEBUG_MENU_BUTTON_WIDTH &&
			theY >= aButtonY && theY < aButtonY + DEBUG_MENU_BUTTON_HEIGHT)
			return ACTION_ADD_SUN + anAction;
	}

	return -1;
}

void DebugMenu::MouseDown(int x, int y, int theClickCount)
{
	mPressedAction = theClickCount > 0 ? GetActionAt(x, y) : -1;
}

void DebugMenu::MouseUp(int x, int y, int theClickCount)
{
	int anAction = theClickCount > 0 ? GetActionAt(x, y) : -1;
	if (anAction == mPressedAction)
	{
		RunAction(anAction);
	}
	mPressedAction = -1;
}

void DebugMenu::RunAction(int theAction)
{
	Board* aBoard = mApp->mBoard;
	if (theAction == ACTION_CLOSE)
	{
		mApp->ToggleDebugMenu();
		return;
	}
	if (aBoard == nullptr && theAction >= ACTION_SPAWN_PLANT && theAction <= ACTION_REMOVE_PLANT)
	{
		mStatus = "No active level.";
		return;
	}

	switch (theAction)
	{
	case ACTION_SEED_PREVIOUS:
	case ACTION_SEED_NEXT:
	{
		const int aSeedCount = static_cast<int>(SeedType::NUM_SEED_TYPES);
		const int aDirection = theAction == ACTION_SEED_NEXT ? 1 : -1;
		do
		{
			mSelectedSeed = (mSelectedSeed + aDirection + aSeedCount) % aSeedCount;
		} while (mSelectedSeed == static_cast<int>(SeedType::SEED_IMITATER));
		mStatus = "Plant selection updated.";
		break;
	}

	case ACTION_COLUMN_PREVIOUS:
		mGridColumn = (mGridColumn + MAX_GRID_SIZE_X - 1) % MAX_GRID_SIZE_X;
		mStatus = "Selected plot updated.";
		break;

	case ACTION_COLUMN_NEXT:
		mGridColumn = (mGridColumn + 1) % MAX_GRID_SIZE_X;
		mStatus = "Selected plot updated.";
		break;

	case ACTION_ROW_PREVIOUS:
		mGridRow = (mGridRow + MAX_GRID_SIZE_Y - 1) % MAX_GRID_SIZE_Y;
		mStatus = "Selected plot updated.";
		break;

	case ACTION_ROW_NEXT:
		mGridRow = (mGridRow + 1) % MAX_GRID_SIZE_Y;
		mStatus = "Selected plot updated.";
		break;

	case ACTION_SPAWN_PLANT:
		if (!IsActiveLevel(mApp, aBoard))
		{
			mStatus = "Planting requires an active level.";
			break;
		}
		if (aBoard->CanPlantAt(mGridColumn, mGridRow, static_cast<SeedType>(mSelectedSeed)) != PlantingReason::PLANTING_OK)
		{
			mStatus = "Selected plant cannot be placed at this plot.";
			break;
		}
		aBoard->AddPlant(mGridColumn, mGridRow, static_cast<SeedType>(mSelectedSeed));
		mStatus = "Plant placed at selected plot.";
		break;

	case ACTION_RATE_SLOWER:
	case ACTION_RATE_FASTER:
	{
		if (!IsActiveLevel(mApp, aBoard))
		{
			mStatus = "Fire-rate controls require an active level.";
			break;
		}
		PlantsOnLawn aPlants;
		aBoard->GetPlantsOnLawn(mGridColumn, mGridRow, &aPlants);
		Plant* aPlant = aPlants.mNormalPlant ? aPlants.mNormalPlant : aPlants.mFlyingPlant;
		if (aPlant == nullptr || aPlant->mSubclass != PlantSubClass::SUBCLASS_SHOOTER)
		{
			mStatus = "Select a shooting plant's plot first.";
			break;
		}
		int aDelta = theAction == ACTION_RATE_SLOWER ? FIRE_RATE_STEP : -FIRE_RATE_STEP;
		aPlant->mLaunchRate = std::clamp(aPlant->mLaunchRate + aDelta, MIN_FIRE_INTERVAL, MAX_FIRE_INTERVAL);
		if (aPlant->mLaunchCounter > aPlant->mLaunchRate)
			aPlant->mLaunchCounter = aPlant->mLaunchRate;
		mStatus = "Fire interval set to " + std::to_string(aPlant->mLaunchRate) + " frames.";
		break;
	}

	case ACTION_ADD_SUN:
		if (aBoard == nullptr)
		{
			mStatus = "No active level.";
			break;
		}
		aBoard->AddSunMoney(500);
		mStatus = "Added 500 sun.";
		break;

	case ACTION_SPAWN_ZOMBIE:
		if (!IsActiveLevel(mApp, aBoard))
		{
			mStatus = "Zombie spawning requires an active level.";
			break;
		}
		aBoard->AddZombie(ZombieType::ZOMBIE_NORMAL, Zombie::ZOMBIE_WAVE_DEBUG);
		mStatus = "Spawned a Normal Zombie.";
		break;

	case ACTION_ADVANCE_WAVE:
		if (!IsActiveLevel(mApp, aBoard) || aBoard->mCurrentWave >= aBoard->mNumWaves)
		{
			mStatus = "No upcoming wave to advance to.";
			break;
		}
		aBoard->mZombieCountDown = 1;
		mStatus = "Next wave queued.";
		break;

	case ACTION_REMOVE_ZOMBIES:
		if (aBoard == nullptr)
		{
			mStatus = "No active level.";
			break;
		}
		aBoard->RemoveAllZombies();
		mStatus = "Removed all zombies.";
		break;

	case ACTION_TOGGLE_PAUSE:
		if (aBoard == nullptr)
		{
			mStatus = "No active level.";
			break;
		}
		aBoard->Pause(!aBoard->mPaused);
		mStatus = aBoard->mPaused ? "Game paused." : "Game resumed.";
		break;

	case ACTION_REMOVE_PLANT:
		if (!IsActiveLevel(mApp, aBoard))
		{
			mStatus = "Plant removal requires an active level.";
			break;
		}
		{
			PlantsOnLawn aPlants;
			aBoard->GetPlantsOnLawn(mGridColumn, mGridRow, &aPlants);
			Plant* aPlotPlants[] = { aPlants.mNormalPlant, aPlants.mFlyingPlant, aPlants.mPumpkinPlant, aPlants.mUnderPlant };
			bool aRemovedPlant = false;
			for (Plant* aPlant : aPlotPlants)
			{
				if (aPlant != nullptr)
				{
					aPlant->Die();
					aRemovedPlant = true;
				}
			}
			mStatus = aRemovedPlant ? "Removed plants at selected plot." : "No plants at selected plot.";
		}
		break;
	}

	if (mApp->mWidgetManager != nullptr)
		mApp->mWidgetManager->MarkAllDirty();
}
