// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_PROJECT_INFO_H
#define DS_PROCESS_PROJECT_INFO_H

#include "Process.h"

/**
 * Prints project info
 */
class ProcessProjectInfo: public Process {
public:
	/** Constructor */
	ProcessProjectInfo(ProgressDlg* progressDlg, DVD* dvd);
    
	/** Returns true, if process need be executed */
	bool IsNeedExecute() override;
    
    /** Returns true, if gauge need be updated */
	bool IsUpdateGauge() override;
	
	/** Executes process */
	bool Execute() override;

private:
    DVD* dvd;
    void PrintInfoLine(const wxString& info, unsigned int inputSize, unsigned int outputSize, double outputDuration,
    		int bitrate);
};

#endif // DS_PROCESS_PROJECT_INFO_H
