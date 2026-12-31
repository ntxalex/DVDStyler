// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later


#ifndef DS_PROCESS_MENU_H
#define DS_PROCESS_MENU_H

#include "ProcessTranscode.h"
class Menu;

/**
 * Implements process of menu generation
 */
class ProcessMenu: public ProcessTranscode {
public:
	/** Constructor */
	ProcessMenu(ProgressDlg* progressDlg, DVD* dvd, wxString dvdTmpDir);
	
	/** Executes process */
	bool Execute() override;
    
	/** Returns true, if process need be executed */
	bool IsNeedExecute() override;

private:
    DVD* dvd;
    int menuSubSteps;
	wxArrayPtrVoid menuVobs;
	wxArrayInt menuWSTypes;
	bool GenerateMenu(Menu* menu, WidescreenType widescreenType, const wxString& menuFile, AudioFormat audioFormat,
			wxString audioFile, int audioBitrate);
};

#endif // DS_PROCESS_MENU_H
