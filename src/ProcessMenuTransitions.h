// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_MENU_TRANSITIONS_H
#define DS_PROCESS_MENU_TRANSITIONS_H

#include "ProcessTranscode.h"
class Menu;
class MenuObject;

/**
 * Implements process of menu transitions generation
 */
class ProcessMenuTransitions: public ProcessTranscode {
public:
	/** Constructor */
	ProcessMenuTransitions(ProgressDlg* progressDlg, DVD* dvd, wxString dvdTmpDir);
	
	/** Executes process */
	bool Execute() override;
    
	/** Returns true, if process need be executed */
	bool IsNeedExecute() override;

private:
    DVD* dvd;
    wxString dvdTmpDir;
    Menu* menu;
	/** Generates a transition from menu to title and join it with title video*/
	bool GenerateMenuTransition(Menu* menu, Vob* vob, DVD* dvd, const wxString& dvdTmpDir);
	/** Generates a transition from menu to title */
	bool GenerateMenuTransitionVideo(Menu* menu, MenuObject* menuObj, const wxString& videoFile, double transitionDur,
			const wxString& transitionFile);
};

#endif // DS_PROCESS_MENU_TRANSITIONS_H
