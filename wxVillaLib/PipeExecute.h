// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later
 
#ifndef PIPE_EXECUTE_H
#define PIPE_EXECUTE_H

#include <wx/string.h>

/** Executes pipe commands and optional read input from file
  * and write output to other file.
  * It also allow you to process output messages f.e. for logging.
  */
class wxPipeExecute
{
  public:
    virtual ~wxPipeExecute() {}

    virtual bool Execute(wxString command, wxString inputFile = wxEmptyString,
                         wxString outputFile = wxEmptyString);
	virtual void ProcessOutput(wxString line) = 0;
	virtual bool IsCanceled() = 0;
};

#endif // PIPE_EXECUTE_H
