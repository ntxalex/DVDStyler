// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_BURN_H
#define DS_PROCESS_BURN_H

#include "Process.h"

class BurnDlg;

/**
 * Implements burn process
 */
class ProcessBurn: public Process {
public:
	/** Constructor */
	ProcessBurn(ProgressDlg* progressDlg, BurnDlg* burnDlg, DVD* dvd, const wxString& dvdOutDir, const wxString& tmpDir);
	
	/** Executes process */
	bool Execute() override;
    
	/** Returns true, if process need be executed */
	bool IsNeedExecute() override;

private:
    BurnDlg* burnDlg;
    DVD* dvd;
    wxString dvdOutDir;
    wxString tmpDir;
};

#endif // DS_PROCESS_BURN_H
