// SPDX-FileCopyrightText: © Alex Thüring
// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef DS_MPEG_H
#define DS_MPEG_H

#include <wx/wx.h>

class MPEG {
  public:
    static bool IsValid(const wxString& fileName);
    static bool HasNavPacks(const wxString& fileName);
};

#endif //DS_MPEG_H
