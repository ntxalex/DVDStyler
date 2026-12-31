// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_FORMAT_DVD_H
#define DS_PROCESS_FORMAT_DVD_H

#include "Process.h"

class BurnDlg;

/**
 * Implements format DVD process
 */
class ProcessFormatDvd: public Process {
public:
	/** Constructor */
	ProcessFormatDvd(ProgressDlg* progressDlg, BurnDlg* burnDlg);
	
	/** Executes process */
	bool Execute() override;
    
	/** Returns true, if process need be executed */
	bool IsNeedExecute() override;

private:
    BurnDlg* burnDlg;
};

#endif // DS_PROCESS_FORMAT_DVD_H
