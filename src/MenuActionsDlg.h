// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef MENUACTIONSDLG_H
#define MENUACTIONSDLG_H

#include "DVD.h"

//(*Headers(MenuActionsDlg)
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/grid.h>
#include <wx/bmpbuttn.h>
#include <wx/dialog.h>
//*)
class MenuPropDlg;

/**
 * Menu actions dialog
 */
class MenuActionsDlg: public wxDialog {
public:
	/** Constructor */
	MenuActionsDlg(MenuPropDlg* parent, DVD* dvd, int tsi, int pgci, vector<DVDAction*> actions);
	~MenuActionsDlg() override;
	
	vector<DVDAction*>& GetActions() { return m_actions; }

private:
	MenuPropDlg* parentDlg;
	DVD* m_dvd;
	int m_tsi;
	int m_pgci;
	vector<DVDAction*> m_actions;
	
	//(*Declarations(MenuActionsDlg)
	wxBitmapButton* m_delBt;
	wxGrid* m_grid;
	wxBitmapButton* m_addBt;
	//*)

	//(*Identifiers(MenuActionsDlg)
	static const long ID_GRID;
	static const long ID_ADD_BT;
	static const long ID_DEL_BT;
	//*)

	//(*Handlers(MenuActionsDlg)
	void OnAddBt(wxCommandEvent& event);
	void OnDelBt(wxCommandEvent& event);
	//*)
	void OnOkBt(wxCommandEvent& event);
	void SetCellEditors(int row);

	DECLARE_EVENT_TABLE()
};

#endif
