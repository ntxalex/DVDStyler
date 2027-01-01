// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef NEW_PROJECT_DLG_H
#define NEW_PROJECT_DLG_H

#include <wx/wx.h>
#include <wxVillaLib/PropDlg.h>
#include "DVD.h"

class NewProjectDlg: public wxPropDlg {
public:
	/**
	 * Constructor. 
	 */
	NewProjectDlg(wxWindow *parent, bool create = true);
	~NewProjectDlg() override {}
	
	wxString GetLabel();
	DvdResolution GetDvdResolution();
	DiscCapacity GetCapacity();
	int GetVideoBitrate();
	int GetAudioBitrate();
	VideoFormat GetVideoFormat();
	AudioFormat GetAudioFormat();
	AspectRatio GetAspectRatio();
	DefaultPostCommand GetDefPostCommand();
	
protected:
	int propIndex;
	virtual void CreatePropPanel(wxSizer* sizer);
	virtual void CreateDVDPropPanel(wxSizer* sizer, DVD* dvd);
	virtual bool SetValues();
	virtual bool Validate();
	
	void UpdateResolutionIcon(int sel);
	void OnChangeResolution(wxCommandEvent& evt);
	DECLARE_EVENT_TABLE()
};

#endif // NEW_PROJECT_DLG_H
