// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later
 
#ifndef DS_MESSAGE_DLG_H
#define DS_MESSAGE_DLG_H

#include <wx/wx.h>
#include <wx/dialog.h>
#include <wx/checkbox.h>

class MessageDlg: public wxDialog {
public:
	MessageDlg(wxWindow *parent, const wxString& message, const wxString& caption, long style = wxOK|wxCENTRE);
	int ShowModal() override;
	bool IsShowAgain();
	
private:
	wxWindow* m_parent;
	wxString m_message;
	wxString m_caption;
	long m_dialogStyle;
	wxCheckBox* m_checkBox;
	void DoCreateMsgdialog();
	void OnYes(wxCommandEvent& event);
	void OnNo(wxCommandEvent& event);
	void OnCancel(wxCommandEvent& event);
	DECLARE_EVENT_TABLE()
};

int MessageBox(const wxString& message, const wxString& caption, long style = wxOK | wxCENTRE,
		wxWindow *parent = NULL);


#endif // DS_MESSAGE_DLG_H
