// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_SLIDESHOW_H
#define DS_PROCESS_SLIDESHOW_H

#include "ProcessTranscode.h"
class Slideshow;
class Slide;
class wxSVGDocument;
class wxSVGElement;

/**
 * Implements process of slideshow generation
 */
class ProcessSlideshow: public ProcessTranscode {
public:
	/** Constructor */
	ProcessSlideshow(ProgressDlg* progressDlg, DVD* dvd, wxString dvdTmpDir);
	
	/** Executes process */
	bool Execute() override;
    
	/** Returns true, if process need be executed */
	bool IsNeedExecute() override;

private:
    DVD* dvd;
    int slideshowSubSteps;
    wxArrayPtrVoid slideshowVobs;
    bool GenerateSlideshow(Slideshow* slideshow, const wxString& vobFile, AudioFormat audioFormat, wxString audioFile,
    		int audioBitrate);
    bool LoadTransition(wxSVGDocument& svg, const wxString& name, Slideshow* slideshow, Slide* slide1, Slide* slide2);
    void SetAnimationDur(wxSVGElement* parent, double dur);
};

#endif // DS_PROCESS_SLIDESHOW_H
