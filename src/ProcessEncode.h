// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_ENCODE_H
#define DS_PROCESS_ENCODE_H

#include "ProcessTranscode.h"

/**
 * Implements encoding process
 */
class ProcessEncode: public ProcessTranscode {
public:
	/** Constructor */
	ProcessEncode(ProgressDlg* progressDlg, DVD* dvd, Cache* cache, wxString dvdTmpDir);
	
	/** Executes process */
	bool Execute() override;
    
	/** Returns true, if process need be executed */
    bool IsNeedExecute() override;

private:
    DVD* dvd;
    Cache* cache;
    int titleSubSteps;
	wxArrayPtrVoid titleVobs;
	wxArrayPtrVoid titleVobs2;
	wxArrayInt titleAspects;
};

#endif // DS_PROCESS_ENCODE_H
