#pragma once

#include <QString>
#include <QStringList>

namespace i18n {

inline constexpr char LanguageSettingKey[] = "language";

// Codes selectable in the UI. The source language comes first, followed by
// every translation embedded in the executable.
QStringList availableLanguages();
QString displayName(const QString &code);

// Loads the stored language, or the Windows display language when none is
// stored, for both the application and Qt's own dialogs.
void installTranslators();

}
