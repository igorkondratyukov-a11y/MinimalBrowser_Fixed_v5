#include "browserprofile.h"
#include <QStandardPaths>
#include <QWebEngineSettings>

BrowserProfile::BrowserProfile(QObject *parent) : QObject(parent) {
    m_profile = new QWebEngineProfile(QStringLiteral("Minimal"), this);
    configurePersistent(m_profile);
}

void BrowserProfile::configurePersistent(QWebEngineProfile *p) const {
    p->setHttpCacheType(QWebEngineProfile::DiskHttpCache);
    p->setPersistentCookiesPolicy(QWebEngineProfile::AllowPersistentCookies);
    p->setPersistentStoragePath(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + QStringLiteral("/webdata"));
    p->setCachePath(QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + QStringLiteral("/webcache"));
    configureCommon(p);
}

void BrowserProfile::configureCommon(QWebEngineProfile *p) const {
    if (auto *s = p->settings()) {
        s->setAttribute(QWebEngineSettings::JavascriptCanOpenWindows, true);
        s->setAttribute(QWebEngineSettings::FullScreenSupportEnabled, false);
        s->setAttribute(QWebEngineSettings::PlaybackRequiresUserGesture, true);
        s->setAttribute(QWebEngineSettings::DnsPrefetchEnabled, true);
    }
}

QWebEngineProfile *BrowserProfile::createIncognitoProfile(QObject *parent) const {
    // A profile constructed without a storage name is off-the-record in Qt 6.
    // Do not assign persistent storage/cache paths to it.
    auto *p = new QWebEngineProfile(parent);
    p->setHttpCacheType(QWebEngineProfile::MemoryHttpCache);
    p->setPersistentCookiesPolicy(QWebEngineProfile::NoPersistentCookies);
    configureCommon(p);
    return p;
}
