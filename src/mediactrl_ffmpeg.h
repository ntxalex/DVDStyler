// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef MEDIA_CTRL_FF_H
#define MEDIA_CTRL_FF_H

#include <wx/mediactrl.h>
#include <vector>
#include "mediaenc.h"
class wxFfmpegMediaDecoder;

class MediaCtrlFF: public wxMediaCtrl {
public:
	MediaCtrlFF(wxWindow* parent, wxWindowID winid, const wxString& fileName = wxEmptyString,
            const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0,
            const wxValidator& validator = wxDefaultValidator, const wxString& name = wxT("mediaCtrl"));
	~MediaCtrlFF() override;
	void SetVideoFormat(VideoFormat videoFormat, AspectRatio aspectRatio,
			const std::vector<int>& pad, const std::vector<int>& crop);
	double GetFps();
	wxFfmpegMediaDecoder& GetDecoder();
	wxImage GetImage();
};

#endif // MEDIA_CTRL_FF_H
