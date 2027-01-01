// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_ECC_DATA_H
#define DS_PROCESS_ECC_DATA_H

#include "Process.h"

class BurnDlg;

/**
 * Implements process of adding the ECC data
 */
class ProcessEccData: public Process {
public:
	/** Constructor */
	ProcessEccData(ProgressDlg* progressDlg, BurnDlg* burnDlg, const wxString& tmpDir);
	
	/** Executes process */
	bool Execute() override;
    
	/** Returns true, if process need be executed */
	bool IsNeedExecute() override;

private:
    BurnDlg* burnDlg;
    wxString tmpDir;
};

#endif // DS_PROCESS_ECC_DATA_H
