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

#ifndef PVZP_LAWN_WIDGET_DEBUGMENU_H
#define PVZP_LAWN_WIDGET_DEBUGMENU_H

#include "../../ConstEnums.h"
#include "widget/Widget.h"
#include <string>

class LawnApp;

class DebugMenu : public Sexy::Widget
{
private:
	LawnApp* mApp;
	bool mIsOpen;
	int mPressedAction;
	int mPage;
	bool mPickerOpen;
	int mPickerOffset;
	int mSelectedSeed;
	int mSelectedZombie;
	int mGridColumn;
	int mGridRow;
	int mSpawnRow;
	std::string mStatus;

	int GetActionAt(int theX, int theY) const;
	void RunAction(int theAction);

public:
	explicit DebugMenu(LawnApp* theApp);
	~DebugMenu() override = default;

	bool IsOpen() const { return mIsOpen; }
	void Open();
	void Close();
	void Draw(Sexy::Graphics* g) override;
	void MouseDown(int x, int y, int theClickCount) override;
	void MouseUp(int x, int y, int theClickCount) override;
	bool SpawnSelectedPlantAt(int theGridX, int theGridY);
	bool SpawnSelectedZombieInRow(int theRow);
	bool SpawnSelectedZombieInRandomRow();
	bool WantsFocus() override { return false; }
};

#endif
