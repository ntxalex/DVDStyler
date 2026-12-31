// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DVDACTION_H
#define DVDACTION_H

#include <wx/wx.h>

enum DVDFileType { DVDSTYLER_XML, DVDAUTHOR_XML, SPUMUX_XML };
class DVD;
class wxSvgXmlNode;

class DVDAction {
public:
	/** Constructor */
	DVDAction(bool vmg = false, wxString id = wxT(""));
	/** Sets if it's a vmgm menu */
	void SetVmg(const bool vmg) { m_vmg = vmg; }
	
	wxString GetId() { return m_id; }
	void SetId(const wxString& id) { m_id = id; }
	wxString AsString(DVD* dvd, bool translate = false);
	
	bool IsCustom() { return m_custom.length()>0; }
	wxString GetCustom() { return m_custom; }
	void SetCustom(wxString action);
	
	int  GetTsi() const { return m_tsi; }
	void SetTsi(int tsi) { m_tsi = tsi; }
	int  GetPgci() const { return m_pgci; }
	void SetPgci(int pgci) { m_pgci = pgci; }
	bool IsMenu() const { return m_menu; }
	void SetMenu(int menu) { m_menu = menu; }
	wxString GetEntry() { return m_entry; }
	void SetEntry(wxString entry) { m_entry = entry; }
	int GetChapter() const { return m_chapter; }
	void SetChapter(int chapter) { m_chapter = chapter; }
	
	bool IsPlayAll() const { return m_playAll; }
	void SetPlayAll(bool value) { m_playAll = value; }
	
	bool IsPlayAllTitlesets() const { return m_playAllTitlesets; }
	void SetPlayAllTitlesets(bool value) { m_playAllTitlesets = value; }
	
	int  GetAudio() const { return m_audio; }
	void SetAudio(int audio) { m_audio = audio; }
	int  GetSubtitle() const { return m_subtitle; }
	void SetSubtitle(int subtitle) { m_subtitle = subtitle; }
	
	/** Returns true if action is valid */
	bool IsValid(DVD* dvd, int tsi, int pgci, bool menu, wxString buttonId = wxT(""),
			bool showMessage = false, bool showSource = true, bool skipInvalidTarget = false);
	/** Returns first jump target or -1 if no jump title action found */
	int FindFirstJump(int tsi);

	wxSvgXmlNode* GetXML(DVDFileType type, DVD* dvd);
	bool PutXML(wxSvgXmlNode* node);
	/** Stores object data to string */
	wxString Serialize();
	/** Restores object from data */
	void Deserialize(const wxString& data);
	
	/** Returns source of action as string */
	static wxString GetSourceStr(DVD* dvd, int tsi, int pgci, bool menu, wxString buttonId);
private:
	bool m_vmg;
	wxString m_id;
	wxString m_custom;
	int m_tsi;
	int m_pgci;
	bool m_menu;
	wxString m_entry;
	int m_chapter;
	bool m_playAll;
	bool m_playAllTitlesets;
	int m_audio;
	int m_subtitle;
	/** Returns true if custom action is valid */
	bool IsCustomValid(wxString msgPrefix, wxString source, DVD* dvd, int tsi, int pgci, bool menu, wxString buttonId);
};

extern const wxArrayString s_entries;

#endif // DVDACTION_H
