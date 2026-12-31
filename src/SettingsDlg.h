// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later
 
#ifndef SETTINGS_DLG_H
#define SETTINGS_DLG_H

#include <wx/wx.h>
#include <wxVillaLib/PropDlg.h>
class Cache;

class SettingsDlg: public wxPropDlg {
public:
    SettingsDlg(wxWindow *parent, Cache* cache);
	~SettingsDlg() override {}

protected:
	void CreatePropPanel(wxSizer* sizer) override;
	bool SetValues() override;
  
private:
	Cache* m_cache;
	wxArrayString m_buttons;
	wxArrayString m_transitions;
	wxTextCtrl* m_directoryEdit;
	wxButton* m_directorySelectButton;
	wxChoice* encoderCtrl;
	wxArrayString modes;
	wxChoice* modeCtrl;
	wxCheckBox* hqCtrl;
	wxCheckBox* xhqCtrl;
	void OnChangeFileBrowserDir(wxCommandEvent& evt);
	void OnResetDontShowFlags(wxCommandEvent& evt);
	void OnClearCache(wxCommandEvent& evt);
	void OnChangeEncoderMode(wxCommandEvent& evt);
	void OnCheckHQ(wxCommandEvent& evt);
	void OnCheckXHQ(wxCommandEvent& evt);
	void AddSpacer(wxSizer* sizer, int size);
	void AddStretchSpacer(wxSizer* sizer, int prop);
	DECLARE_EVENT_TABLE()
};

#endif // TEXT_PROP_DLG_H
