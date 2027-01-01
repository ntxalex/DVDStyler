// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef STATUSBAR_H_
#define STATUSBAR_H_

#include <wx/statusbr.h>
#include <wx/gauge.h>
#include <wx/choice.h>
#include <wx/stattext.h>

class StatusBar: public wxStatusBar {
public:
	StatusBar(wxWindow* parent);
	~StatusBar() override;

	/** Sets fill status of DVD */
	void SetFillStatus(int dur, int durTotal, int resultBitrate);

	void OnSize(wxSizeEvent& event);

private:
	wxGauge* m_gauge;
	wxStaticText* m_fillText;
	wxStaticText* m_bitrate;
	DECLARE_EVENT_TABLE()
};

#endif // STATUSBAR_H_
