// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_DVD_FILESYSTEM_H
#define DS_PROCESS_DVD_FILESYSTEM_H

#include "Process.h"

/**
 * Implements process of DVD file system generation
 */
class ProcessDvdFilesystem: public Process {
public:
	/** Constructor */
	ProcessDvdFilesystem(ProgressDlg* progressDlg, DVD* dvd, const wxString& dvdTmpDir, const wxString& dvdOutDir);
	
	/** Executes process */
	bool Execute() override;
    
	/** Returns true, if process need be executed */
	bool IsNeedExecute() override;

private:
    DVD* dvd;
    wxString dvdTmpDir;
    wxString dvdOutDir;
	void PrintProjectTranscodedInfo();
	void PrintInfoLine(const wxString& info, int transcodedSize);
};

#endif // DS_PROCESS_DVD_FILESYSTEM_H
