// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef SLIDESHOW_H
#define SLIDESHOW_H

#include "DVDAction.h"
#include "mediaenc.h"
#include <vector>
using namespace std;

class Slide {
public:
	Slide() {}
	Slide(const wxString& filename): m_filename(filename) {}
	Slide(wxSvgXmlNode* node) { PutXML(node); }
	
	wxString GetFilename() { return m_filename; }
	void SetFilename(const wxString& filename) { m_filename = filename; }
	
	const wxString& GetTransition() const { return m_transition; }
	void SetTransition(const wxString& transition) { m_transition = transition; }
	
	wxSvgXmlNode* GetXML();
	bool PutXML(wxSvgXmlNode* node);
  
protected:
	wxString m_filename;
	wxString m_transition;
};

class Slideshow {
public:
	Slideshow(VideoFormat videoFormat = vfPAL, AspectRatio aspectRatio = ar4_3);
	Slideshow(wxSvgXmlNode* node);
	Slideshow(const Slideshow& slideshow);
	~Slideshow();
	
	VideoFormat GetVideoFormat() const { return m_videoFormat; }
	void SetVideoFormat(VideoFormat format) { m_videoFormat = format; }
	wxSize GetResolution();
	AspectRatio GetAspectRatio() const { return m_aspectRatio; }
	void SetAspectRatio(AspectRatio aspectRatio) { m_aspectRatio = aspectRatio; }
	float GetFPS();
	
	int GetDuration() const { return m_duration; }
	void SetDuration(int duration) { m_duration = duration; }
	
	const wxString& GetTransition() const { return m_transition; }
	void SetTransition(const wxString& transition) { m_transition = transition; }
	
	unsigned int GetCount() const { return m_slides.size(); }
	unsigned int size() const { return m_slides.size(); }
	Slide* GetSlide(const unsigned int idx) const { return m_slides[idx]; }
	void AddSlide(Slide* slide) { m_slides.push_back(slide); }
	void RemoveSlide(const unsigned int idx) { m_slides.erase(m_slides.begin() + idx); }
	void Clear();
	
	wxImage GetThumbImage(int width, int height);
	wxImage GetImage(int index);
	/** Returns total duration of slideshow (sec) */
	int GetResultDuration();
	
	wxSvgXmlNode* GetXML(DVDFileType type, wxSvgXmlNode* node = nullptr);
	bool PutXML(wxSvgXmlNode* node);
	
	static void GetTransitions(wxArrayString& transitions, wxArrayString& labels);
  
protected:
	VideoFormat m_videoFormat;
	AspectRatio m_aspectRatio;
	int m_duration;
	wxString m_transition;
	vector<Slide*> m_slides;
};

#endif //SLIDESHOW_H
