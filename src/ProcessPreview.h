// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_PREVIEW_H
#define DS_PROCESS_PREVIEW_H

#include "Process.h"

class BurnDlg;

/**
 * Implements preview process
 */
class ProcessPreview: public Process {
public:
	/** Constructor */
	ProcessPreview(ProgressDlg* progressDlg, BurnDlg* burnDlg, const wxString& dvdOutDir);
    
	/** Returns true, if process need be executed */
	bool IsNeedExecute() override;
    
    /** Returns true, if gauge need be updated */
	bool IsUpdateGauge() override;
	
	/** Executes process */
	bool Execute() override;

private:
    BurnDlg* burnDlg;
    wxString dvdOutDir;
};

#endif // DS_PROCESS_PREVIEW_H
