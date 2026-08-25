#ifndef BROWSERPROFILE_H
#define BROWSERPROFILE_H
#include <QObject>
#include <QWebEngineProfile>

class BrowserProfile : public QObject {
    Q_OBJECT
public:
    explicit BrowserProfile(QObject *parent = nullptr);
    QWebEngineProfile *profile() const { return m_profile; }
    QWebEngineProfile *createIncognitoProfile(QObject *parent = nullptr) const;
private:
    void configurePersistent(QWebEngineProfile *profile) const;
    void configureCommon(QWebEngineProfile *profile) const;
    QWebEngineProfile *m_profile = nullptr;
};
#endif
