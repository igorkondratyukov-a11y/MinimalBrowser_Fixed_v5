#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QUrl>
#include <QPointer>
#include <QHash>
#include <QStringList>

class QAction; class QComboBox; class QLineEdit; class QPushButton; class QTabWidget; class QWebEngineView; class QWebEnginePage; class QWebEngineProfile; class BrowserProfile; class WarpManager; class QCloseEvent; class QPropertyAnimation;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
protected: void closeEvent(QCloseEvent *) override;
private slots:
    void onBackClicked(); void onForwardClicked(); void onReloadClicked(); void onHomeClicked(); void onAddressEntered();
    void onUrlChanged(const QUrl &); void onPageTitleChanged(const QString &); void onCurrentTabChanged(int); void closeTab(int);
    void newTab(); void newIncognitoTab(); void toggleHistory(); void onVpnToggled(bool); void handleDownload(class QWebEngineDownloadRequest *);
private:
    struct Tab { QWebEngineView *view = nullptr; QWebEngineProfile *profile = nullptr; bool incognito = false; };
    void setupUi(); void setupConnections(); void updateNavigationButtons(); void navigateToInput(const QString &);
    QUrl buildSearchUrl(const QString &) const; QWebEngineView *currentView() const; QWebEnginePage *currentPage() const;
    int createTab(bool activate, bool incognito); void updateCurrentTabUi(); void showMinimalHome(QWebEngineView *); void installTabCloseButton(int);
    void addHistoryEntry(const QUrl &, const QString &); void animateTab(QWebEngineView *, bool opening = true); void animateToolbar();
    QAction *m_backAction=nullptr,*m_forwardAction=nullptr,*m_reloadAction=nullptr,*m_homeAction=nullptr,*m_historyAction=nullptr,*m_incognitoAction=nullptr;
    QLineEdit *m_addressBar=nullptr; QComboBox *m_searchEngineCombo=nullptr; QPushButton *m_goButton=nullptr,*m_newTabButton=nullptr,*m_vpnButton=nullptr; QTabWidget *m_tabs=nullptr;
    BrowserProfile *m_browserProfile=nullptr; WarpManager *m_warpManager=nullptr; QHash<QWebEngineView*, Tab> m_tabData; QStringList m_history; bool m_historyVisible=false;
};
#endif
