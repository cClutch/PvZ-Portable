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

using namespace Sexy;

namespace
{
constexpr int DEBUG_MENU_X = 12;
constexpr int DEBUG_MENU_Y = 12;
constexpr int DEBUG_MENU_WIDTH = 274;
constexpr int DEBUG_MENU_HEIGHT = 340;
constexpr int DEBUG_MENU_BUTTON_X = 24;
constexpr int DEBUG_MENU_BUTTON_Y = 70;
constexpr int DEBUG_MENU_BUTTON_WIDTH = 250;
constexpr int DEBUG_MENU_BUTTON_HEIGHT = 30;
constexpr int DEBUG_MENU_BUTTON_GAP = 3;
constexpr int DEBUG_MENU_BUTTON_COUNT = 7;

const char* GetButtonLabel(int theAction, const Board* theBoard)
{
	switch (theAction)
	{
	case 0: return "Add 500 Sun";
	case 1: return "Spawn Peashooter";
	case 2: return "Spawn Normal Zombie";
	case 3: return "Advance Wave";
	case 4: return "Remove All Zombies";
	case 5: return theBoard && theBoard->mPaused ? "Resume Game" : "Pause Game";
	case 6: return "Close Debug Menu";
	default: return "";
	}
}
}

DebugMenu::DebugMenu(LawnApp* theApp) : mApp(theApp), mIsOpen(false), mPressedAction(-1)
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
	g->DrawString("Tools apply to the active level.", DEBUG_MENU_X + 12, DEBUG_MENU_Y + 45);

	for (int anAction = 0; anAction < DEBUG_MENU_BUTTON_COUNT; anAction++)
	{
		int aButtonY = DEBUG_MENU_BUTTON_Y + anAction * (DEBUG_MENU_BUTTON_HEIGHT + DEBUG_MENU_BUTTON_GAP);
		g->SetColor(Color(65, 75, 58, 245));
		g->FillRect(DEBUG_MENU_BUTTON_X, aButtonY, DEBUG_MENU_BUTTON_WIDTH, DEBUG_MENU_BUTTON_HEIGHT);
		g->SetColor(Color(150, 170, 125));
		g->DrawRect(DEBUG_MENU_BUTTON_X, aButtonY, DEBUG_MENU_BUTTON_WIDTH, DEBUG_MENU_BUTTON_HEIGHT);
		g->SetColor(Color::White);
		g->DrawString(GetButtonLabel(anAction, mApp->mBoard), DEBUG_MENU_BUTTON_X + 10, aButtonY + 21);
	}

	g->SetColor(Color(255, 220, 130));
	g->DrawString(mStatus, DEBUG_MENU_X + 12, DEBUG_MENU_Y + DEBUG_MENU_HEIGHT - 12);
}

int DebugMenu::GetActionAt(int theX, int theY) const
{
	for (int anAction = 0; anAction < DEBUG_MENU_BUTTON_COUNT; anAction++)
	{
		int aButtonY = DEBUG_MENU_BUTTON_Y + anAction * (DEBUG_MENU_BUTTON_HEIGHT + DEBUG_MENU_BUTTON_GAP);
		if (theX >= DEBUG_MENU_BUTTON_X && theX < DEBUG_MENU_BUTTON_X + DEBUG_MENU_BUTTON_WIDTH &&
			theY >= aButtonY && theY < aButtonY + DEBUG_MENU_BUTTON_HEIGHT)
		{
			return anAction;
		}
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
	if (theAction == 6)
	{
		mApp->ToggleDebugMenu();
		return;
	}
	if (aBoard == nullptr)
	{
		mStatus = "No active level.";
		return;
	}

	switch (theAction)
	{
	case 0:
		aBoard->AddSunMoney(500);
		mStatus = "Added 500 sun.";
		break;

	case 1:
		if (mApp->mGameScene != GameScenes::SCENE_PLAYING || aBoard->mLevelComplete)
		{
			mStatus = "Planting requires an active level.";
			break;
		}
		for (int aCol = 0; aCol < MAX_GRID_SIZE_X; aCol++)
		{
			for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
			{
				if (aBoard->CanPlantAt(aCol, aRow, SeedType::SEED_PEASHOOTER) == PlantingReason::PLANTING_OK)
				{
					aBoard->AddPlant(aCol, aRow, SeedType::SEED_PEASHOOTER);
					mStatus = "Peashooter placed.";
					return;
				}
			}
		}
		mStatus = "No legal space for a Peashooter.";
		break;

	case 2:
		if (mApp->mGameScene != GameScenes::SCENE_PLAYING || aBoard->mLevelComplete)
		{
			mStatus = "Zombie spawning requires an active level.";
			break;
		}
		aBoard->AddZombie(ZombieType::ZOMBIE_NORMAL, Zombie::ZOMBIE_WAVE_DEBUG);
		mStatus = "Spawned a Normal Zombie.";
		break;

	case 3:
		if (mApp->mGameScene != GameScenes::SCENE_PLAYING || aBoard->mLevelComplete ||
			aBoard->mCurrentWave >= aBoard->mNumWaves)
		{
			mStatus = "No upcoming wave to advance to.";
			break;
		}
		aBoard->mZombieCountDown = 1;
		mStatus = "Next wave queued.";
		break;

	case 4:
		aBoard->RemoveAllZombies();
		mStatus = "Removed all zombies.";
		break;

	case 5:
		aBoard->Pause(!aBoard->mPaused);
		mStatus = aBoard->mPaused ? "Game paused." : "Game resumed.";
		break;
	}

	if (mApp->mWidgetManager != nullptr)
		mApp->mWidgetManager->MarkAllDirty();
}
