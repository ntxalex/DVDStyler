// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_PROCESS_SUBTITLES_H
#define DS_PROCESS_SUBTITLES_H

#include "ProcessTranscode.h"
class TextSub;

/**
 * Implements process of subtitles multiplexing
 */
class ProcessSubtitles: public ProcessTranscode {
public:
	/** Constructor */
	ProcessSubtitles(ProgressDlg* progressDlg, DVD* dvd, Cache* cache, wxString dvdTmpDir);
	
	/** Executes process */
	bool Execute() override;
    
	/** Returns true, if process need be executed */
	bool IsNeedExecute() override;

private:
    DVD* dvd;
    Cache* cache;
    int subtitleSubSteps;
	wxArrayPtrVoid subtitleVobs;
	wxArrayInt subtitleTsi;
	bool MultiplexSubtitles(const wxString& vobFile, TextSub* textSub, unsigned int streamIdx, VideoFormat videoFormat,
			const wxString& resultFile);
};

#endif // DS_PROCESS_SUBTITLES_H
