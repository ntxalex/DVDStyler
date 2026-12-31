// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_ISO_IMAGE_H
#define DS_PROCESS_ISO_IMAGE_H

#include "Process.h"

class BurnDlg;

#define TMP_ISO wxT("dvd-out.iso")

/**
 * Implements process of ISO image generation
 */
class ProcessIsoImage: public Process {
public:
	/** Constructor */
	ProcessIsoImage(ProgressDlg* progressDlg, BurnDlg* burnDlg, DVD* dvd, Cache* cache, const wxString& dvdOutDir,
			const wxString& tmpDir);
	
	/** Executes process */
	bool Execute() override;
    
	/** Returns true, if process need be executed */
    bool IsNeedExecute() override;

private:
    BurnDlg* burnDlg;
    DVD* dvd;
    Cache* cache;
    wxString dvdOutDir;
    wxString tmpDir;
};

#endif // DS_PROCESS_ISO_IMAGE_H
