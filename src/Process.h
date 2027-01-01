// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_H
#define DS_PROCESS_H

#include "ProgressDlg.h"

/**
 * Abstract process class
 */
class Process {
public:
	/** Constructor */
	Process(ProgressDlg* progressDlg) { this->progressDlg = progressDlg; }
	/** Denstructor */
	virtual ~Process() {}
	
	/** Executes process */
    virtual bool Execute() = 0;
    
    /** Returns true, if process need be executed */
    virtual bool IsNeedExecute() = 0;
    
    /** Returns true, if gauge need be updated */
    virtual bool IsUpdateGauge() { return true; };

protected:
    ProgressDlg* progressDlg;
	
	/** Executes given command */
	virtual bool Exec(wxString command, wxString inputFile = wxEmptyString, wxString outputFile = wxEmptyString);
	
	/** Executes given command in background */
	virtual bool ExecAsync(wxString command);
	
	/** Removes given file and print error message if it failed */
	virtual bool RemoveFile(wxString fname);
};  

#endif // DS_PROCESS_H
