// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef ABOUT_H
#define ABOUT_H

#include <wx/wx.h>
#include <wx/html/htmlwin.h>
#include "Version.h" //APP_VERSION and APP_COPYRIGHT_YEARS

const wxString APP_MAINT		= wxString(wxT("Alex Thüring"), wxConvUTF8);
const wxString APP_NAME			= _T("DVDStyler");
const wxString APP_LICENCE		= _T("GPL");
const wxString APP_COPYRIGHT	= wxT("(c) ") + wxString(wxT(APP_COPYRIGHT_YEARS)) + wxT(" ") + APP_MAINT;
const wxString APP_WEBSITE		= _T("http://www.dvdstyler.org");

class About: public wxDialog {
public:
	About (wxWindow *parent);
    
private:
	void OnLinkClicked(wxHtmlLinkEvent& event);
	DECLARE_EVENT_TABLE()
};
#endif // ABOUT_H
