// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later
 
#ifndef DVD_PROP_DLG_H
#define DVD_PROP_DLG_H

#include <wx/wx.h>
#include <wxVillaLib/PropDlg.h>
#include "NewProjectDlg.h"

class DVDPropDlg: public NewProjectDlg {
public:
    DVDPropDlg(wxWindow *parent, DVD* dvd);

    ~DVDPropDlg() override {}

protected:
	void CreatePropPanel(wxSizer* sizer) override;
	bool SetValues() override;

private:
	DVD* m_dvd;
	/** Returns list of possible first play commands */
	wxArrayString GetFPCommands();
};

#endif // DVD_PROP_DLG_H
