// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef WXVILLALIB_SCONV_H
#define WXVILLALIB_SCONV_H

#include <wx/wx.h>

class SConv
{
  public:
	static wxString ToString(wxColour value, bool withNumberSign = true);
	static wxColour ToColour(wxString value);
	
	static wxString ToString(wxFont value);
	static wxFont ToFont(wxString value);
};

#endif // WXVILLALIB_SCONV_H
