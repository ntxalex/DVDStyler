// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DVDSTYLER_LANGUAGES_H
#define DVDSTYLER_LANGUAGES_H

#include <wx/wx.h>
#include <wxVillaLib/PropDlg.h>

int ChooseLanguage(int defLanguage);
const wxArrayString& GetLangNames();
wxString GetLangName(wxString langCode);
wxString GetLangCode(int index);
const BitmapArray& GetLangBitmaps();

#endif // DVDSTYLER_LANGUAGES_H
