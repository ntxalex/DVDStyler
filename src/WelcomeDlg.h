// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef WELCOME_DLG_H
#define WELCOME_DLG_H

#include "NewProjectDlg.h"

class WelcomeDlg: public NewProjectDlg {
public:
	WelcomeDlg(wxWindow *parent);
	~WelcomeDlg() override {}
	
	bool IsNewProject();
	wxString GetOpenFilename();
	
protected:
	void CreatePropPanel(wxSizer* sizer) override;
	bool SetValues() override;
	
private:
	wxRadioButton* m_newProjectBt;
	wxRadioButton* m_openProjectBt;
	wxListBox* m_listBox;
	void OnChooseNew(wxCommandEvent& event);
	void OnChooseOpen(wxCommandEvent& event);
	void OnSetFocus(wxChildFocusEvent& event);
	void OnListBoxDClick(wxCommandEvent& event);
	
    DECLARE_EVENT_TABLE()
};

#endif // WELCOME_DLG_H
