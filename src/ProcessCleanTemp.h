// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_CLEAN_TEMP_H
#define DS_PROCESS_CLEAN_TEMP_H

#include "Process.h"

/**
 * Implements process of temporary directory cleaning
 */
class ProcessCleanTemp: public Process {
public:
	/** Constructor */
	ProcessCleanTemp(ProgressDlg* progressDlg, const wxString& tmpDir, const wxString& dvdTmpDir, const wxString& dvdOutDir);
    
	/** Returns true, if process need be executed */
	bool IsNeedExecute() override;
    
    /** Returns true, if gauge need be updated */
    bool IsUpdateGauge() override;
	
	/** Executes process */
	bool Execute() override;
	
	/** Removes given temporary directory and all temporary files in it */
	bool DeleteTempFiles(bool delOutDir);

private:
    wxString tmpDir;
    wxString dvdTmpDir;
    wxString dvdOutDir;
	
	/** Removes given directory and all files in it */
	bool DeleteDir(wxString dir);
};

#endif // DS_PROCESS_CLEAN_TEMP_H
