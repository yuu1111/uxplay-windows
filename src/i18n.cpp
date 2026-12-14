#include "i18n.h"

#include <QCoreApplication>
#include <QDir>
#include <QLibraryInfo>
#include <QLocale>
#include <QSettings>
#include <QTranslator>

namespace {
const QString SourceLanguage = QStringLiteral("en");
const QString ResourceDirectory = QStringLiteral(":/i18n");
const QString CatalogPrefix = QStringLiteral("uxplay-windows_");

bool installTranslator(const QLocale &locale, const QString &catalog,
                       const QString &directory) {
    auto *translator = new QTranslator(QCoreApplication::instance());
    if (!translator->load(locale, catalog, QStringLiteral("_"), directory)) {
        delete translator;
        return false;
    }
    QCoreApplication::installTranslator(translator);
    return true;
}
}

namespace i18n {

QStringList availableLanguages() {
    QStringList codes{SourceLanguage};
    const QStringList catalogs = QDir(ResourceDirectory).entryList(
        {CatalogPrefix + QStringLiteral("*.qm")}, QDir::Files, QDir::Name);
    for (const QString &catalog : catalogs) {
        codes << catalog.mid(CatalogPrefix.size()).chopped(3);
    }
    return codes;
}

QString displayName(const QString &code) {
    // nativeLanguageName() reports "American English" for "en", which would
    // misdescribe the untranslated source strings.
    if (code == SourceLanguage) {
        return QStringLiteral("English");
    }
    QString name = QLocale(code).nativeLanguageName();
    if (!name.isEmpty()) {
        name[0] = name[0].toUpper();
    }
    return name.isEmpty() ? code : name;
}

void installTranslators() {
    const QString stored =
        QSettings().value(LanguageSettingKey).toString();
    const QLocale locale = stored.isEmpty() ? QLocale::system() : QLocale(stored);
    QLocale::setDefault(locale);

    installTranslator(locale, CatalogPrefix.chopped(1), ResourceDirectory);

    const QString bundled =
        QDir(QCoreApplication::applicationDirPath()).filePath("translations");
    if (!installTranslator(locale, QStringLiteral("qt"), bundled)) {
        installTranslator(locale, QStringLiteral("qt"),
                          QLibraryInfo::path(QLibraryInfo::TranslationsPath));
    }
}

}
