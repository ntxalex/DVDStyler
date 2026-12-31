// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DVDSTYLER_DIRCTRL_H
#define DVDSTYLER_DIRCTRL_H

#include <wx/wx.h>
#include <wx/dirctrl.h>

class DirCtrl: public wxGenericDirCtrl {
public:
	DirCtrl(wxWindow* parent, const wxWindowID id = wxID_ANY);
	~DirCtrl() override;
private:
	wxMenu* m_contextMenu;
	void OnMouseUp(wxMouseEvent &event);
	void OnKeyDown(wxKeyEvent& event);
	void OnRefresh(wxCommandEvent& event);
	DECLARE_EVENT_TABLE()
};

#endif // DVDSTYLER_DIRCTRL_H
