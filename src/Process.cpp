// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#include "Process.h"
#include "ProcessExecute.h"

bool Process::Exec(wxString command, wxString inputFile, wxString outputFile) {
	ProcessExecute exec(progressDlg);
	return exec.Execute(command, inputFile, outputFile);
}

bool Process::ExecAsync(wxString command) {
	progressDlg->AddDetailMsg(_("Executing command: ") + command);
	return wxExecute(command) != 0;
}

bool Process::RemoveFile(wxString fname) {
	if (wxFileExists(fname) && !wxRemoveFile(fname)) {
		progressDlg->AddDetailMsg(wxString::Format(_("Can't remove file '%s'"), fname.c_str()), *wxRED);
		return false;
	}
	return true;
}
