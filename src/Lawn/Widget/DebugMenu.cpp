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
#include "../../PvzpLib/PvzpStringFile.h"
#include <algorithm>
#include <array>
#include <format>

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
constexpr int DEBUG_MENU_TABS_Y = 70;
constexpr int DEBUG_MENU_PAGE_LABEL_Y = 110;
constexpr int DEBUG_MENU_SELECTOR_Y = 124;
constexpr int DEBUG_MENU_PLOT_LABEL_Y = 166;
constexpr int DEBUG_MENU_PLOT_Y = 180;
constexpr int DEBUG_MENU_SPAWN_Y = 226;
constexpr int DEBUG_MENU_RATE_LABEL_Y = 270;
constexpr int DEBUG_MENU_RATE_Y = 284;
constexpr int DEBUG_MENU_ZOMBIE_ROW_LABEL_Y = 170;
constexpr int DEBUG_MENU_ZOMBIE_ROW_Y = 182;
constexpr int DEBUG_MENU_ZOMBIE_SPAWN_Y = 226;
constexpr int DEBUG_MENU_TOOLS_Y = 126;
constexpr int DEBUG_MENU_TOOL_COUNT = 6;
constexpr int DEBUG_PICKER_X = DEBUG_MENU_X + DEBUG_MENU_WIDTH + 8;
constexpr int DEBUG_PICKER_Y = 108;
constexpr int DEBUG_PICKER_WIDTH = 252;
constexpr int DEBUG_PICKER_HEIGHT = 304;
constexpr int DEBUG_PICKER_HEADER_HEIGHT = 32;
constexpr int DEBUG_PICKER_ROW_HEIGHT = 28;
constexpr int DEBUG_PICKER_ROW_GAP = 2;
constexpr int DEBUG_PICKER_VISIBLE_COUNT = 8;
constexpr int DEBUG_PICKER_FOOTER_Y = DEBUG_PICKER_Y + DEBUG_PICKER_HEADER_HEIGHT +
	DEBUG_PICKER_VISIBLE_COUNT * (DEBUG_PICKER_ROW_HEIGHT + DEBUG_PICKER_ROW_GAP) + 2;
constexpr int FIRE_RATE_STEP = 5;
constexpr int MIN_FIRE_INTERVAL = 15;
constexpr int MAX_FIRE_INTERVAL = 600;
constexpr int PLANT_TYPE_COUNT = static_cast<int>(SeedType::SEED_IMITATER) + 1;

enum DebugPage
{
	PAGE_PLANTS,
	PAGE_ZOMBIES,
	PAGE_TOOLS
};

enum DebugAction
{
	ACTION_OPEN_PLANTS,
	ACTION_OPEN_ZOMBIES,
	ACTION_OPEN_TOOLS,
	ACTION_OPEN_PICKER,
	ACTION_PICKER_PREVIOUS,
	ACTION_PICKER_NEXT,
	ACTION_SEED_PREVIOUS,
	ACTION_SEED_NEXT,
	ACTION_COLUMN_PREVIOUS,
	ACTION_COLUMN_NEXT,
	ACTION_ROW_PREVIOUS,
	ACTION_ROW_NEXT,
	ACTION_SPAWN_PLANT,
	ACTION_RATE_SLOWER,
	ACTION_RATE_FASTER,
	ACTION_ZOMBIE_PREVIOUS,
	ACTION_ZOMBIE_NEXT,
	ACTION_SPAWN_ROW_PREVIOUS,
	ACTION_SPAWN_ROW_NEXT,
	ACTION_SPAWN_SELECTED_ZOMBIE,
	ACTION_ADD_SUN,
	ACTION_ADVANCE_WAVE,
	ACTION_REMOVE_ZOMBIES,
	ACTION_TOGGLE_PAUSE,
	ACTION_REMOVE_PLANT,
	ACTION_TOGGLE_FREE_PLANTING,
	ACTION_SPAWN_RANDOM_ZOMBIE,
	ACTION_CLOSE
};

constexpr int ACTION_PICK_PLANT_BASE = 1000;
constexpr int ACTION_PICK_ZOMBIE_BASE = 1100;
constexpr std::array<int, DEBUG_MENU_TOOL_COUNT> DEBUG_TOOL_ACTIONS = {
	ACTION_ADD_SUN,
	ACTION_ADVANCE_WAVE,
	ACTION_REMOVE_ZOMBIES,
	ACTION_TOGGLE_PAUSE,
	ACTION_TOGGLE_FREE_PLANTING,
	ACTION_CLOSE
};

constexpr std::array<ZombieType, 26> DEBUG_ZOMBIE_TYPES = {
	ZombieType::ZOMBIE_NORMAL,
	ZombieType::ZOMBIE_FLAG,
	ZombieType::ZOMBIE_TRAFFIC_CONE,
	ZombieType::ZOMBIE_POLEVAULTER,
	ZombieType::ZOMBIE_PAIL,
	ZombieType::ZOMBIE_NEWSPAPER,
	ZombieType::ZOMBIE_DOOR,
	ZombieType::ZOMBIE_FOOTBALL,
	ZombieType::ZOMBIE_DANCER,
	ZombieType::ZOMBIE_BACKUP_DANCER,
	ZombieType::ZOMBIE_DUCKY_TUBE,
	ZombieType::ZOMBIE_SNORKEL,
	ZombieType::ZOMBIE_ZAMBONI,
	ZombieType::ZOMBIE_BOBSLED,
	ZombieType::ZOMBIE_DOLPHIN_RIDER,
	ZombieType::ZOMBIE_JACK_IN_THE_BOX,
	ZombieType::ZOMBIE_BALLOON,
	ZombieType::ZOMBIE_DIGGER,
	ZombieType::ZOMBIE_POGO,
	ZombieType::ZOMBIE_YETI,
	ZombieType::ZOMBIE_BUNGEE,
	ZombieType::ZOMBIE_LADDER,
	ZombieType::ZOMBIE_CATAPULT,
	ZombieType::ZOMBIE_GARGANTUAR,
	ZombieType::ZOMBIE_IMP,
	ZombieType::ZOMBIE_REDEYE_GARGANTUAR
};

const char* GetToolLabel(int theAction, const Board* theBoard, bool isFreePlantingEnabled)
{
	switch (theAction)
	{
	case ACTION_ADD_SUN: return "Add 500 Sun";
	case ACTION_ADVANCE_WAVE: return "Advance Wave";
	case ACTION_REMOVE_ZOMBIES: return "Remove All Zombies";
	case ACTION_TOGGLE_PAUSE: return theBoard && theBoard->mPaused ? "Resume Game" : "Pause Game";
	case ACTION_TOGGLE_FREE_PLANTING: return isFreePlantingEnabled ? "Free Planting: On" : "Free Planting: Off";
	case ACTION_CLOSE: return "Close Debug Menu";
	default: return "";
	}
}

bool IsActiveLevel(const LawnApp* theApp, const Board* theBoard)
{
	return theApp->mGameScene == GameScenes::SCENE_PLAYING && !theBoard->mLevelComplete;
}

std::string GetZombieLabel(ZombieType theType)
{
	const ZombieDefinition& aZombieDef = GetZombieDefinition(theType);
	return std::string(PvzpStringTranslate(std::format("[{}]", aZombieDef.mZombieName)));
}
}

DebugMenu::DebugMenu(LawnApp* theApp)
	: mApp(theApp), mIsOpen(false), mPressedAction(-1), mPage(PAGE_PLANTS), mPickerOpen(false), mPickerOffset(0),
	  mSelectedSeed(SeedType::SEED_PEASHOOTER), mSelectedZombie(0), mGridColumn(0), mGridRow(0), mSpawnRow(0)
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
	mPickerOpen = false;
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
	g->DrawString("Choose a submenu to configure spawns and tools.", DEBUG_MENU_X + 12, DEBUG_MENU_Y + 45);

	auto DrawButton = [g](int theX, int theY, int theWidth, const std::string& theLabel)
	{
		g->SetColor(Color(65, 75, 58, 245));
		g->FillRect(theX, theY, theWidth, DEBUG_MENU_BUTTON_HEIGHT);
		g->SetColor(Color(150, 170, 125));
		g->DrawRect(theX, theY, theWidth, DEBUG_MENU_BUTTON_HEIGHT);
		g->SetColor(Color::White);
		g->DrawString(theLabel, theX + 8, theY + 20);
	};

	DrawButton(24, DEBUG_MENU_TABS_Y, 104, "Plants");
	DrawButton(140, DEBUG_MENU_TABS_Y, 104, "Zombies");
	DrawButton(256, DEBUG_MENU_TABS_Y, 104, "Tools");
	g->SetColor(Color(255, 220, 130));
	const char* aPageName = mPage == PAGE_PLANTS ? "Plant Controls" :
		mPage == PAGE_ZOMBIES ? "Zombie Controls" : "Game Tools";
	g->DrawString(aPageName, DEBUG_MENU_X + 12, DEBUG_MENU_PAGE_LABEL_Y);

	if (mPage == PAGE_PLANTS)
	{
		DrawButton(24, DEBUG_MENU_SELECTOR_Y, 30, "<");
		DrawButton(58, DEBUG_MENU_SELECTOR_Y, 268, "Choose Plant: " +
			Plant::GetNameString(static_cast<SeedType>(mSelectedSeed),
				mSelectedSeed == static_cast<int>(SeedType::SEED_IMITATER) ?
					SeedType::SEED_PEASHOOTER : SeedType::SEED_NONE));
		DrawButton(330, DEBUG_MENU_SELECTOR_Y, 30, ">");

		g->SetColor(Color(220, 220, 220));
		g->DrawString("Select Plot (column / row)", DEBUG_MENU_X + 12, DEBUG_MENU_PLOT_LABEL_Y);
		g->DrawString("Column", 31, DEBUG_MENU_PLOT_Y + 20);
		DrawButton(82, DEBUG_MENU_PLOT_Y, 28, "-");
		DrawButton(112, DEBUG_MENU_PLOT_Y, 38, std::to_string(mGridColumn + 1));
		DrawButton(152, DEBUG_MENU_PLOT_Y, 28, "+");
		g->DrawString("Row", 202, DEBUG_MENU_PLOT_Y + 20);
		DrawButton(232, DEBUG_MENU_PLOT_Y, 28, "-");
		DrawButton(262, DEBUG_MENU_PLOT_Y, 38, std::to_string(mGridRow + 1));
		DrawButton(302, DEBUG_MENU_PLOT_Y, 28, "+");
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
		g->DrawString(aFireRateText, DEBUG_MENU_X + 12, DEBUG_MENU_RATE_LABEL_Y);
		DrawButton(24, DEBUG_MENU_RATE_Y, 164, "Slower (+5 frames)");
		DrawButton(196, DEBUG_MENU_RATE_Y, 164, "Faster (-5 frames)");
		DrawButton(DEBUG_MENU_BUTTON_X, 328, DEBUG_MENU_BUTTON_WIDTH, "Remove Plants at Selected Plot");
		g->SetColor(Color(200, 200, 200));
		g->DrawString("F2: plant selected at cursor plot", DEBUG_MENU_X + 12, 382);
	}
	else if (mPage == PAGE_ZOMBIES)
	{
		DrawButton(24, DEBUG_MENU_SELECTOR_Y, 30, "<");
		DrawButton(58, DEBUG_MENU_SELECTOR_Y, 268, "Choose Zombie: " +
			GetZombieLabel(DEBUG_ZOMBIE_TYPES[mSelectedZombie]));
		DrawButton(330, DEBUG_MENU_SELECTOR_Y, 30, ">");

		g->SetColor(Color(220, 220, 220));
		g->DrawString("Spawn row (1-6)", DEBUG_MENU_X + 12, DEBUG_MENU_ZOMBIE_ROW_LABEL_Y);
		DrawButton(92, DEBUG_MENU_ZOMBIE_ROW_Y, 44, "-");
		DrawButton(142, DEBUG_MENU_ZOMBIE_ROW_Y, 44, std::to_string(mSpawnRow + 1));
		DrawButton(192, DEBUG_MENU_ZOMBIE_ROW_Y, 44, "+");
		DrawButton(DEBUG_MENU_BUTTON_X, DEBUG_MENU_ZOMBIE_SPAWN_Y, DEBUG_MENU_BUTTON_WIDTH, "Spawn Selected Zombie in Row");
		DrawButton(DEBUG_MENU_BUTTON_X, 270, DEBUG_MENU_BUTTON_WIDTH, "Spawn Selected Zombie in Random Row");
		DrawButton(DEBUG_MENU_BUTTON_X, 314, DEBUG_MENU_BUTTON_WIDTH, "Remove All Zombies");
		g->SetColor(Color(200, 200, 200));
		g->DrawString("F3: selected zombie in cursor row", DEBUG_MENU_X + 12, 366);
		g->DrawString("Some types need specific rows.", DEBUG_MENU_X + 12, 386);
	}
	else
	{
		for (int anAction = 0; anAction < DEBUG_MENU_TOOL_COUNT; anAction++)
		{
			int anActionCode = DEBUG_TOOL_ACTIONS[anAction];
			int aButtonY = DEBUG_MENU_TOOLS_Y + anAction * (DEBUG_MENU_BUTTON_HEIGHT + DEBUG_MENU_BUTTON_GAP);
			DrawButton(DEBUG_MENU_BUTTON_X, aButtonY, DEBUG_MENU_BUTTON_WIDTH,
				GetToolLabel(anActionCode, mApp->mBoard, mApp->mEasyPlantingCheat));
		}
	}

	if (mPickerOpen && mPage != PAGE_TOOLS)
	{
		const bool aPlantPicker = mPage == PAGE_PLANTS;
		const int anItemCount = aPlantPicker ? PLANT_TYPE_COUNT : static_cast<int>(DEBUG_ZOMBIE_TYPES.size());
		const int aSelectedIndex = aPlantPicker ? mSelectedSeed : mSelectedZombie;
		const int aMaxOffset = std::max(0, anItemCount - DEBUG_PICKER_VISIBLE_COUNT);
		const int anOffset = std::clamp(mPickerOffset, 0, aMaxOffset);

		g->SetColor(Color(20, 25, 30, 245));
		g->FillRect(DEBUG_PICKER_X, DEBUG_PICKER_Y, DEBUG_PICKER_WIDTH, DEBUG_PICKER_HEIGHT);
		g->SetColor(Color(190, 210, 170));
		g->DrawRect(DEBUG_PICKER_X, DEBUG_PICKER_Y, DEBUG_PICKER_WIDTH, DEBUG_PICKER_HEIGHT);
		g->SetColor(Color::White);
		g->DrawString(aPlantPicker ? "Select Plant" : "Select Zombie", DEBUG_PICKER_X + 10, DEBUG_PICKER_Y + 22);

		for (int anItem = 0; anItem < DEBUG_PICKER_VISIBLE_COUNT; anItem++)
		{
			int anIndex = anOffset + anItem;
			if (anIndex >= anItemCount)
				break;
			int anItemY = DEBUG_PICKER_Y + DEBUG_PICKER_HEADER_HEIGHT +
				anItem * (DEBUG_PICKER_ROW_HEIGHT + DEBUG_PICKER_ROW_GAP);
			bool aSelected = anIndex == aSelectedIndex;
			g->SetColor(aSelected ? Color(120, 110, 55, 255) : Color(65, 75, 58, 245));
			g->FillRect(DEBUG_PICKER_X + 8, anItemY, DEBUG_PICKER_WIDTH - 16, DEBUG_PICKER_ROW_HEIGHT);
			g->SetColor(aSelected ? Color(255, 220, 130) : Color(150, 170, 125));
			g->DrawRect(DEBUG_PICKER_X + 8, anItemY, DEBUG_PICKER_WIDTH - 16, DEBUG_PICKER_ROW_HEIGHT);
			g->SetColor(Color::White);
			std::string aLabel = aPlantPicker ?
				Plant::GetNameString(static_cast<SeedType>(anIndex),
					anIndex == static_cast<int>(SeedType::SEED_IMITATER) ?
						SeedType::SEED_PEASHOOTER : SeedType::SEED_NONE) :
				GetZombieLabel(DEBUG_ZOMBIE_TYPES[anIndex]);
			g->DrawString(aLabel, DEBUG_PICKER_X + 16, anItemY + 20);
		}

		DrawButton(DEBUG_PICKER_X + 8, DEBUG_PICKER_FOOTER_Y, 112, "Previous");
		DrawButton(DEBUG_PICKER_X + 124, DEBUG_PICKER_FOOTER_Y, 120, "Next");
	}

	g->SetColor(Color(255, 220, 130));
	g->DrawString(mStatus, DEBUG_MENU_X + 12, DEBUG_MENU_Y + DEBUG_MENU_HEIGHT - 4);
}

int DebugMenu::GetActionAt(int theX, int theY) const
{
	if (mPickerOpen && mPage != PAGE_TOOLS &&
		theX >= DEBUG_PICKER_X && theX < DEBUG_PICKER_X + DEBUG_PICKER_WIDTH &&
		theY >= DEBUG_PICKER_Y && theY < DEBUG_PICKER_Y + DEBUG_PICKER_HEIGHT)
	{
		const bool aPlantPicker = mPage == PAGE_PLANTS;
		const int anItemCount = aPlantPicker ? PLANT_TYPE_COUNT : static_cast<int>(DEBUG_ZOMBIE_TYPES.size());
		const int aMaxOffset = std::max(0, anItemCount - DEBUG_PICKER_VISIBLE_COUNT);
		const int anOffset = std::clamp(mPickerOffset, 0, aMaxOffset);
		int aRowsTop = DEBUG_PICKER_Y + DEBUG_PICKER_HEADER_HEIGHT;
		if (theY >= aRowsTop && theY < aRowsTop +
			DEBUG_PICKER_VISIBLE_COUNT * (DEBUG_PICKER_ROW_HEIGHT + DEBUG_PICKER_ROW_GAP))
		{
			int aRelativeY = theY - aRowsTop;
			if (aRelativeY % (DEBUG_PICKER_ROW_HEIGHT + DEBUG_PICKER_ROW_GAP) < DEBUG_PICKER_ROW_HEIGHT)
			{
				int anItem = aRelativeY / (DEBUG_PICKER_ROW_HEIGHT + DEBUG_PICKER_ROW_GAP);
				int anIndex = anOffset + anItem;
				if (anIndex < anItemCount)
					return (aPlantPicker ? ACTION_PICK_PLANT_BASE : ACTION_PICK_ZOMBIE_BASE) + anIndex;
			}
		}
		if (theY >= DEBUG_PICKER_FOOTER_Y && theY < DEBUG_PICKER_FOOTER_Y + DEBUG_MENU_BUTTON_HEIGHT)
		{
			if (theX < DEBUG_PICKER_X + 124)
				return ACTION_PICKER_PREVIOUS;
			return ACTION_PICKER_NEXT;
		}
		return -1;
	}

	if (theY >= DEBUG_MENU_TABS_Y && theY < DEBUG_MENU_TABS_Y + DEBUG_MENU_BUTTON_HEIGHT)
	{
		if (theX >= 24 && theX < 128) return ACTION_OPEN_PLANTS;
		if (theX >= 140 && theX < 244) return ACTION_OPEN_ZOMBIES;
		if (theX >= 256 && theX < 360) return ACTION_OPEN_TOOLS;
	}

	if (mPage == PAGE_PLANTS)
	{
		if (theY >= DEBUG_MENU_SELECTOR_Y && theY < DEBUG_MENU_SELECTOR_Y + DEBUG_MENU_BUTTON_HEIGHT)
		{
			if (theX >= 24 && theX < 54) return ACTION_SEED_PREVIOUS;
			if (theX >= 330 && theX < 360) return ACTION_SEED_NEXT;
			if (theX >= 58 && theX < 326) return ACTION_OPEN_PICKER;
		}
		if (theY >= DEBUG_MENU_PLOT_Y && theY < DEBUG_MENU_PLOT_Y + DEBUG_MENU_BUTTON_HEIGHT)
		{
			if (theX >= 82 && theX < 110) return ACTION_COLUMN_PREVIOUS;
			if (theX >= 152 && theX < 180) return ACTION_COLUMN_NEXT;
			if (theX >= 232 && theX < 260) return ACTION_ROW_PREVIOUS;
			if (theX >= 302 && theX < 330) return ACTION_ROW_NEXT;
		}
		if (theY >= DEBUG_MENU_SPAWN_Y && theY < DEBUG_MENU_SPAWN_Y + DEBUG_MENU_BUTTON_HEIGHT &&
			theX >= DEBUG_MENU_BUTTON_X && theX < DEBUG_MENU_BUTTON_X + DEBUG_MENU_BUTTON_WIDTH)
			return ACTION_SPAWN_PLANT;
		if (theY >= DEBUG_MENU_RATE_Y && theY < DEBUG_MENU_RATE_Y + DEBUG_MENU_BUTTON_HEIGHT)
		{
			if (theX >= 24 && theX < 188) return ACTION_RATE_SLOWER;
			if (theX >= 196 && theX < 360) return ACTION_RATE_FASTER;
		}
		if (theY >= 328 && theY < 328 + DEBUG_MENU_BUTTON_HEIGHT &&
			theX >= DEBUG_MENU_BUTTON_X && theX < DEBUG_MENU_BUTTON_X + DEBUG_MENU_BUTTON_WIDTH)
			return ACTION_REMOVE_PLANT;
	}
	else if (mPage == PAGE_ZOMBIES)
	{
		if (theY >= DEBUG_MENU_SELECTOR_Y && theY < DEBUG_MENU_SELECTOR_Y + DEBUG_MENU_BUTTON_HEIGHT)
		{
			if (theX >= 24 && theX < 54) return ACTION_ZOMBIE_PREVIOUS;
			if (theX >= 330 && theX < 360) return ACTION_ZOMBIE_NEXT;
			if (theX >= 58 && theX < 326) return ACTION_OPEN_PICKER;
		}
		if (theY >= DEBUG_MENU_ZOMBIE_ROW_Y && theY < DEBUG_MENU_ZOMBIE_ROW_Y + DEBUG_MENU_BUTTON_HEIGHT)
		{
			if (theX >= 92 && theX < 136) return ACTION_SPAWN_ROW_PREVIOUS;
			if (theX >= 192 && theX < 236) return ACTION_SPAWN_ROW_NEXT;
		}
		if (theY >= DEBUG_MENU_ZOMBIE_SPAWN_Y && theY < DEBUG_MENU_ZOMBIE_SPAWN_Y + DEBUG_MENU_BUTTON_HEIGHT &&
			theX >= DEBUG_MENU_BUTTON_X && theX < DEBUG_MENU_BUTTON_X + DEBUG_MENU_BUTTON_WIDTH)
			return ACTION_SPAWN_SELECTED_ZOMBIE;
		if (theY >= 270 && theY < 270 + DEBUG_MENU_BUTTON_HEIGHT &&
			theX >= DEBUG_MENU_BUTTON_X && theX < DEBUG_MENU_BUTTON_X + DEBUG_MENU_BUTTON_WIDTH)
			return ACTION_SPAWN_RANDOM_ZOMBIE;
		if (theY >= 314 && theY < 314 + DEBUG_MENU_BUTTON_HEIGHT &&
			theX >= DEBUG_MENU_BUTTON_X && theX < DEBUG_MENU_BUTTON_X + DEBUG_MENU_BUTTON_WIDTH)
			return ACTION_REMOVE_ZOMBIES;
	}
	else
	{
		for (int anAction = 0; anAction < DEBUG_MENU_TOOL_COUNT; anAction++)
		{
			int aButtonY = DEBUG_MENU_TOOLS_Y + anAction * (DEBUG_MENU_BUTTON_HEIGHT + DEBUG_MENU_BUTTON_GAP);
			if (theX >= DEBUG_MENU_BUTTON_X && theX < DEBUG_MENU_BUTTON_X + DEBUG_MENU_BUTTON_WIDTH &&
				theY >= aButtonY && theY < aButtonY + DEBUG_MENU_BUTTON_HEIGHT)
				return DEBUG_TOOL_ACTIONS[anAction];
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
	if (anAction >= 0 && anAction == mPressedAction)
	{
		RunAction(anAction);
	}
	else if (mPickerOpen &&
		(x < DEBUG_PICKER_X || x >= DEBUG_PICKER_X + DEBUG_PICKER_WIDTH ||
		 y < DEBUG_PICKER_Y || y >= DEBUG_PICKER_Y + DEBUG_PICKER_HEIGHT))
	{
		mPickerOpen = false;
		if (mApp->mWidgetManager != nullptr)
			mApp->mWidgetManager->MarkAllDirty();
	}
	mPressedAction = -1;
}

bool DebugMenu::SpawnSelectedPlantAt(int theGridX, int theGridY)
{
	Board* aBoard = mApp->mBoard;
	bool aSpawned = false;
	if (aBoard == nullptr || !IsActiveLevel(mApp, aBoard))
	{
		mStatus = "Planting requires an active level.";
	}
	else
	{
		SeedType aSeedType = static_cast<SeedType>(mSelectedSeed);
		if (aBoard->CanPlantAt(theGridX, theGridY, aSeedType) != PlantingReason::PLANTING_OK)
		{
			mStatus = "Selected plant cannot be placed at this plot.";
		}
		else
		{
			SeedType anImitaterType = aSeedType == SeedType::SEED_IMITATER ?
				SeedType::SEED_PEASHOOTER : SeedType::SEED_NONE;
			aBoard->AddPlant(theGridX, theGridY, aSeedType, anImitaterType);
			mStatus = "Plant placed at selected plot.";
			aSpawned = true;
		}
	}
	if (mApp->mWidgetManager != nullptr)
		mApp->mWidgetManager->MarkAllDirty();
	return aSpawned;
}

bool DebugMenu::SpawnSelectedZombieInRow(int theRow)
{
	Board* aBoard = mApp->mBoard;
	bool aSpawned = false;
	if (aBoard == nullptr || !IsActiveLevel(mApp, aBoard))
	{
		mStatus = "Zombie spawning requires an active level.";
	}
	else if (theRow < 0 || theRow >= MAX_GRID_SIZE_Y)
	{
		mStatus = "Select a valid row first.";
	}
	else if (!aBoard->RowCanHaveZombieType(theRow, DEBUG_ZOMBIE_TYPES[mSelectedZombie]))
	{
		mStatus = "Selected zombie cannot spawn in this row.";
	}
	else if (aBoard->AddZombieInRow(DEBUG_ZOMBIE_TYPES[mSelectedZombie], theRow, Zombie::ZOMBIE_WAVE_DEBUG) == nullptr)
	{
		mStatus = "Zombie limit reached.";
	}
	else
	{
		mStatus = "Spawned selected zombie in row " + std::to_string(theRow + 1) + ".";
		aSpawned = true;
	}
	if (mApp->mWidgetManager != nullptr)
		mApp->mWidgetManager->MarkAllDirty();
	return aSpawned;
}

bool DebugMenu::SpawnSelectedZombieInRandomRow()
{
	Board* aBoard = mApp->mBoard;
	bool aSpawned = false;
	if (aBoard == nullptr || !IsActiveLevel(mApp, aBoard))
	{
		mStatus = "Zombie spawning requires an active level.";
	}
	else
	{
		int aValidRows[MAX_GRID_SIZE_Y];
		int aValidRowCount = 0;
		for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
		{
			if (aBoard->RowCanHaveZombieType(aRow, DEBUG_ZOMBIE_TYPES[mSelectedZombie]))
				aValidRows[aValidRowCount++] = aRow;
		}
		if (aValidRowCount == 0)
		{
			mStatus = "Selected zombie cannot spawn in any row.";
		}
		else if (aBoard->AddZombieInRow(DEBUG_ZOMBIE_TYPES[mSelectedZombie],
			aValidRows[Sexy::Rand(aValidRowCount)], Zombie::ZOMBIE_WAVE_DEBUG) == nullptr)
		{
			mStatus = "Zombie limit reached.";
		}
		else
		{
			mStatus = "Spawned selected zombie in a random row.";
			aSpawned = true;
		}
	}
	if (mApp->mWidgetManager != nullptr)
		mApp->mWidgetManager->MarkAllDirty();
	return aSpawned;
}

void DebugMenu::RunAction(int theAction)
{
	Board* aBoard = mApp->mBoard;
	if (theAction >= ACTION_PICK_PLANT_BASE && theAction < ACTION_PICK_PLANT_BASE + PLANT_TYPE_COUNT)
	{
		mSelectedSeed = theAction - ACTION_PICK_PLANT_BASE;
		mPickerOpen = false;
		mStatus = "Plant selection updated.";
		if (mApp->mWidgetManager != nullptr)
			mApp->mWidgetManager->MarkAllDirty();
		return;
	}
	if (theAction >= ACTION_PICK_ZOMBIE_BASE &&
		theAction < ACTION_PICK_ZOMBIE_BASE + static_cast<int>(DEBUG_ZOMBIE_TYPES.size()))
	{
		mSelectedZombie = theAction - ACTION_PICK_ZOMBIE_BASE;
		mPickerOpen = false;
		mStatus = "Zombie selection updated.";
		if (mApp->mWidgetManager != nullptr)
			mApp->mWidgetManager->MarkAllDirty();
		return;
	}
	if (theAction == ACTION_OPEN_PLANTS || theAction == ACTION_OPEN_ZOMBIES || theAction == ACTION_OPEN_TOOLS)
	{
		mPage = theAction == ACTION_OPEN_PLANTS ? PAGE_PLANTS :
			theAction == ACTION_OPEN_ZOMBIES ? PAGE_ZOMBIES : PAGE_TOOLS;
		mPickerOpen = false;
		mStatus.clear();
		if (mApp->mWidgetManager != nullptr)
			mApp->mWidgetManager->MarkAllDirty();
		return;
	}
	if (theAction == ACTION_CLOSE)
	{
		mApp->ToggleDebugMenu();
		return;
	}
	if (mPickerOpen && theAction != ACTION_PICKER_PREVIOUS && theAction != ACTION_PICKER_NEXT &&
		theAction != ACTION_OPEN_PICKER)
		mPickerOpen = false;

	switch (theAction)
	{
	case ACTION_OPEN_PICKER:
		mPickerOpen = true;
		mPickerOffset = (mPage == PAGE_PLANTS ? mSelectedSeed : mSelectedZombie) /
			DEBUG_PICKER_VISIBLE_COUNT * DEBUG_PICKER_VISIBLE_COUNT;
		mStatus.clear();
		break;

	case ACTION_PICKER_PREVIOUS:
		mPickerOffset = std::max(0, mPickerOffset - DEBUG_PICKER_VISIBLE_COUNT);
		break;

	case ACTION_PICKER_NEXT:
	{
		int anItemCount = mPage == PAGE_PLANTS ? PLANT_TYPE_COUNT : static_cast<int>(DEBUG_ZOMBIE_TYPES.size());
		int aMaxOffset = std::max(0, anItemCount - DEBUG_PICKER_VISIBLE_COUNT);
		mPickerOffset = std::min(aMaxOffset, mPickerOffset + DEBUG_PICKER_VISIBLE_COUNT);
		break;
	}

	case ACTION_SEED_PREVIOUS:
	case ACTION_SEED_NEXT:
	{
		const int aSeedCount = PLANT_TYPE_COUNT;
		const int aDirection = theAction == ACTION_SEED_NEXT ? 1 : -1;
		mSelectedSeed = (mSelectedSeed + aDirection + aSeedCount) % aSeedCount;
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

	case ACTION_ZOMBIE_PREVIOUS:
		mSelectedZombie = (mSelectedZombie + static_cast<int>(DEBUG_ZOMBIE_TYPES.size()) - 1) %
			static_cast<int>(DEBUG_ZOMBIE_TYPES.size());
		mStatus = "Zombie selection updated.";
		break;

	case ACTION_ZOMBIE_NEXT:
		mSelectedZombie = (mSelectedZombie + 1) % static_cast<int>(DEBUG_ZOMBIE_TYPES.size());
		mStatus = "Zombie selection updated.";
		break;

	case ACTION_SPAWN_ROW_PREVIOUS:
		mSpawnRow = (mSpawnRow + MAX_GRID_SIZE_Y - 1) % MAX_GRID_SIZE_Y;
		mStatus = "Zombie spawn row updated.";
		break;

	case ACTION_SPAWN_ROW_NEXT:
		mSpawnRow = (mSpawnRow + 1) % MAX_GRID_SIZE_Y;
		mStatus = "Zombie spawn row updated.";
		break;

	case ACTION_SPAWN_PLANT:
	{
		SpawnSelectedPlantAt(mGridColumn, mGridRow);
		break;
	}

	case ACTION_SPAWN_SELECTED_ZOMBIE:
		SpawnSelectedZombieInRow(mSpawnRow);
		break;

	case ACTION_SPAWN_RANDOM_ZOMBIE:
		SpawnSelectedZombieInRandomRow();
		break;

	case ACTION_RATE_SLOWER:
	case ACTION_RATE_FASTER:
	{
		if (aBoard == nullptr)
		{
			mStatus = "No active level.";
			break;
		}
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

	case ACTION_TOGGLE_FREE_PLANTING:
		if (aBoard == nullptr || !IsActiveLevel(mApp, aBoard))
		{
			mStatus = "Free planting requires an active level.";
			break;
		}
		mApp->mEasyPlantingCheat = !mApp->mEasyPlantingCheat;
		mStatus = mApp->mEasyPlantingCheat ? "Free planting enabled." : "Free planting disabled.";
		break;

	case ACTION_ADVANCE_WAVE:
		if (aBoard == nullptr || !IsActiveLevel(mApp, aBoard) || aBoard->mCurrentWave >= aBoard->mNumWaves)
		{
			mStatus = "No upcoming wave to advance to.";
			break;
		}
		aBoard->mZombieCountDown = 1;
		mStatus = "Next wave queued.";
		break;

	case ACTION_REMOVE_ZOMBIES:
		if (aBoard == nullptr || !IsActiveLevel(mApp, aBoard))
		{
			mStatus = "Zombie removal requires an active level.";
			break;
		}
		aBoard->RemoveAllZombies();
		mStatus = "Removed all zombies.";
		break;

	case ACTION_TOGGLE_PAUSE:
		if (aBoard == nullptr || !IsActiveLevel(mApp, aBoard))
		{
			mStatus = "Pausing requires an active level.";
			break;
		}
		aBoard->Pause(!aBoard->mPaused);
		mStatus = aBoard->mPaused ? "Game paused." : "Game resumed.";
		break;

	case ACTION_REMOVE_PLANT:
		if (aBoard == nullptr || !IsActiveLevel(mApp, aBoard))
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
