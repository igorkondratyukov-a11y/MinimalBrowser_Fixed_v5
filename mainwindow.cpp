#include "mainwindow.h"
#include "browserprofile.h"
#include "warpmanager.h"
#include <QAction>
#include <QApplication>
#include <QCloseEvent>
#include <QComboBox>
#include <QCursor>
#include <QFileDialog>
#include <QFileInfo>
#include <QHash>
#include <QInputDialog>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLineEdit>
#include <QMenu>
#include <QMessageBox>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QShortcut>
#include <QStandardPaths>
#include <QStyle>
#include <QTabBar>
#include <QTabWidget>
#include <QToolBar>
#include <QToolButton>
#include <QUrlQuery>
#include <QWebEngineDownloadRequest>
#include <QWebEngineHistory>
#include <QWebEngineNewWindowRequest>
#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QWebEngineSettings>
#include <QWebEngineView>
#include <QSettings>

MainWindow::MainWindow(QWidget *parent):QMainWindow(parent){
    m_browserProfile=new BrowserProfile(this); m_warpManager=new WarpManager(this); setupUi(); setupConnections(); resize(1280,820); setWindowTitle("Minimal"); newTab();
}
MainWindow::~MainWindow(){m_warpManager->stop();}
void MainWindow::closeEvent(QCloseEvent *e){m_warpManager->stop(); QMainWindow::closeEvent(e);}
void MainWindow::setupUi(){
    setMinimumSize(850,600);
    setStyleSheet(R"(QMainWindow{background:#0f1012}QToolBar{background:#151619;border:0;border-bottom:1px solid #24262b;spacing:6px;padding:7px 9px}QToolButton,QPushButton{color:#dfe2e8;background:transparent;border:0;border-radius:10px;padding:7px}QToolButton:hover,QPushButton:hover{background:#25282e}QLineEdit,QComboBox{background:#1b1d21;color:#eee;border:1px solid #2b2e35;border-radius:12px;padding:8px 11px}QLineEdit:focus{border:1px solid #5c616c}QTabWidget::pane{border:0;background:#0f1012}QTabBar{background:#151619}QTabBar::tab{background:#1b1d21;color:#8d929c;padding:8px 12px;margin:4px 2px 4px 0;min-width:110px;border:1px solid #25282e;border-radius:9px}QTabBar::tab:selected{background:#262930;color:#fff;border-color:#3a3e46}QToolButton#tabCloseButton{color:#888;background:transparent;padding:0;font-size:16px}QToolButton#tabCloseButton:hover{background:#3a3e47;color:#fff})");
    auto *tb=new QToolBar("Navigation",this);tb->setMovable(false);addToolBar(tb);auto *s=style();
    m_backAction=tb->addAction(s->standardIcon(QStyle::SP_ArrowBack),"Back");m_forwardAction=tb->addAction(s->standardIcon(QStyle::SP_ArrowForward),"Forward");m_reloadAction=tb->addAction(s->standardIcon(QStyle::SP_BrowserReload),"Reload");m_homeAction=tb->addAction(s->standardIcon(QStyle::SP_DirHomeIcon),"Home");
    m_addressBar=new QLineEdit(this);m_addressBar->setPlaceholderText("Search or enter address");m_addressBar->setClearButtonEnabled(true);m_addressBar->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);tb->addWidget(m_addressBar);
    m_searchEngineCombo=new QComboBox(this);m_searchEngineCombo->addItems({"Google","DuckDuckGo"});tb->addWidget(m_searchEngineCombo);
    m_goButton=new QPushButton("Go",this);tb->addWidget(m_goButton);m_newTabButton=new QPushButton("+",this);m_newTabButton->setFixedWidth(38);tb->addWidget(m_newTabButton);
    m_historyAction=tb->addAction("History");m_incognitoAction=tb->addAction("Incognito");m_vpnButton=new QPushButton("WARP",this);m_vpnButton->setCheckable(true);tb->addWidget(m_vpnButton);
    m_tabs=new QTabWidget(this);m_tabs->setDocumentMode(true);m_tabs->setTabsClosable(true);m_tabs->setMovable(true);setCentralWidget(m_tabs);
}
void MainWindow::setupConnections(){
    connect(m_backAction,&QAction::triggered,this,&MainWindow::onBackClicked);connect(m_forwardAction,&QAction::triggered,this,&MainWindow::onForwardClicked);connect(m_reloadAction,&QAction::triggered,this,&MainWindow::onReloadClicked);connect(m_homeAction,&QAction::triggered,this,&MainWindow::onHomeClicked);connect(m_addressBar,&QLineEdit::returnPressed,this,&MainWindow::onAddressEntered);connect(m_goButton,&QPushButton::clicked,this,&MainWindow::onAddressEntered);connect(m_newTabButton,&QPushButton::clicked,this,&MainWindow::newTab);connect(m_historyAction,&QAction::triggered,this,&MainWindow::toggleHistory);connect(m_incognitoAction,&QAction::triggered,this,&MainWindow::newIncognitoTab);connect(m_tabs,&QTabWidget::currentChanged,this,&MainWindow::onCurrentTabChanged);connect(m_tabs,&QTabWidget::tabCloseRequested,this,&MainWindow::closeTab);connect(m_vpnButton,&QPushButton::toggled,this,&MainWindow::onVpnToggled);connect(m_warpManager,&WarpManager::errorOccurred,this,[this](const QString &s){m_vpnButton->setChecked(false);QMessageBox::warning(this,"WARP",s);});
    connect(m_browserProfile->profile(),&QWebEngineProfile::downloadRequested,this,&MainWindow::handleDownload);
    auto sc=[this](const char*k,auto f){auto*x=new QShortcut(QKeySequence(k),this);connect(x,&QShortcut::activated,this,f);};sc("Ctrl+L",[this]{m_addressBar->setFocus();m_addressBar->selectAll();});sc("F6",[this]{m_addressBar->setFocus();m_addressBar->selectAll();});sc("Ctrl+T",[this]{newTab();});sc("Ctrl+Shift+N",[this]{newIncognitoTab();});sc("Ctrl+H",[this]{toggleHistory();});sc("Ctrl+W",[this]{closeTab(m_tabs->currentIndex());});sc("Ctrl+R",[this]{onReloadClicked();});sc("Alt+Left",[this]{onBackClicked();});sc("Alt+Right",[this]{onForwardClicked();});
}
int MainWindow::createTab(bool activate,bool incognito){
    auto *v=new QWebEngineView(m_tabs);QWebEngineProfile *p=incognito?m_browserProfile->createIncognitoProfile(v):m_browserProfile->profile();auto *page=new QWebEnginePage(p,v);v->setPage(page);int i=m_tabs->addTab(v,incognito?"Incognito":"New tab");installTabCloseButton(i);m_tabData.insert(v,{v,p,incognito});
    connect(page,&QWebEnginePage::urlChanged,this,[this,v](const QUrl&u){if(v==currentView())onUrlChanged(u);});
    connect(page,&QWebEnginePage::titleChanged,this,[this,v](const QString&t){int i=m_tabs->indexOf(v);if(i>=0)m_tabs->setTabText(i,(m_tabData.value(v).incognito?"Incognito: ":"")+t.left(24));if(v==currentView())onPageTitleChanged(t);});
    connect(page,&QWebEnginePage::loadFinished,this,[this,v](bool ok){if(ok)addHistoryEntry(v->url(),v->title());if(v==currentView())updateNavigationButtons();});
    connect(page,&QWebEnginePage::newWindowRequested,this,[this](QWebEngineNewWindowRequest&r){int i=createTab(r.destination()!=QWebEngineNewWindowRequest::InNewBackgroundTab,false);auto*v=qobject_cast<QWebEngineView*>(m_tabs->widget(i));r.openIn(v->page());});
    showMinimalHome(v);if(activate)m_tabs->setCurrentIndex(i);animateTab(v);return i;
}
void MainWindow::newTab(){createTab(true,false);}void MainWindow::newIncognitoTab(){createTab(true,true);}
void MainWindow::closeTab(int i){if(i<0||i>=m_tabs->count())return;if(m_tabs->count()==1){showMinimalHome(currentView());return;}auto*w=m_tabs->widget(i);auto*v=qobject_cast<QWebEngineView*>(w);m_tabData.remove(v);m_tabs->removeTab(i);w->deleteLater();}
void MainWindow::installTabCloseButton(int i){auto*b=new QToolButton(m_tabs->tabBar());b->setObjectName("tabCloseButton");b->setText("×");b->setFixedSize(22,22);connect(b,&QToolButton::clicked,this,[this,b]{for(int i=0;i<m_tabs->count();++i)if(m_tabs->tabBar()->tabButton(i,QTabBar::RightSide)==b){closeTab(i);break;}});m_tabs->tabBar()->setTabButton(i,QTabBar::RightSide,b);}
QWebEngineView*MainWindow::currentView()const{return qobject_cast<QWebEngineView*>(m_tabs->currentWidget());}QWebEnginePage*MainWindow::currentPage()const{return currentView()?currentView()->page():nullptr;}
void MainWindow::onCurrentTabChanged(int){updateCurrentTabUi();}void MainWindow::updateCurrentTabUi(){auto*v=currentView();if(!v)return;m_addressBar->setText(v->url().scheme()=="about"?"":v->url().toString());updateNavigationButtons();setWindowTitle(v->title().isEmpty()?"Minimal":v->title()+" — Minimal");}
void MainWindow::onBackClicked(){if(currentPage())currentPage()->triggerAction(QWebEnginePage::Back);}void MainWindow::onForwardClicked(){if(currentPage())currentPage()->triggerAction(QWebEnginePage::Forward);}void MainWindow::onReloadClicked(){if(currentPage())currentPage()->triggerAction(QWebEnginePage::Reload);}void MainWindow::onHomeClicked(){if(currentView())showMinimalHome(currentView());}
void MainWindow::onAddressEntered(){auto t=m_addressBar->text().trimmed();if(!t.isEmpty())navigateToInput(t);}void MainWindow::onUrlChanged(const QUrl&u){m_addressBar->setText(u.scheme()=="about"?"":u.toString());updateNavigationButtons();}void MainWindow::onPageTitleChanged(const QString&t){setWindowTitle(t.isEmpty()?"Minimal":t+" — Minimal");}
void MainWindow::updateNavigationButtons(){auto*p=currentPage();m_backAction->setEnabled(p&&p->history()->canGoBack());m_forwardAction->setEnabled(p&&p->history()->canGoForward());}
QUrl MainWindow::buildSearchUrl(const QString&q)const{auto e=QUrl::toPercentEncoding(q);return QUrl((m_searchEngineCombo->currentIndex()==0?"https://www.google.com/search?q=":"https://duckduckgo.com/?q=")+QString::fromLatin1(e));}
void MainWindow::navigateToInput(const QString&i){if(!currentPage())return;if(i.contains("://")){currentPage()->load(QUrl(i));return;}if(!i.contains(' ')&&i.contains('.')){currentPage()->load(QUrl("https://"+i));return;}currentPage()->load(buildSearchUrl(i));}
void MainWindow::addHistoryEntry(const QUrl&u,const QString&t){if(!u.isValid()||!u.scheme().startsWith("http"))return;QSettings s;QStringList h=s.value("history/entries").toStringList();QString e=t.isEmpty()?u.toString():t+"\t"+u.toString();h.removeAll(e);h.prepend(e);while(h.size()>200)h.removeLast();s.setValue("history/entries",h);}
void MainWindow::toggleHistory(){QSettings s;QStringList h=s.value("history/entries").toStringList();QMenu menu(this);menu.setTitle("Search history");for(const auto&e:h){const auto parts=e.split('\t');QAction*a=menu.addAction(parts.value(0).isEmpty()?parts.value(1):parts.value(0));a->setToolTip(parts.value(1));connect(a,&QAction::triggered,this,[this,url=parts.value(1)]{if(currentPage())currentPage()->load(QUrl(url));});}if(h.isEmpty())menu.addAction("No history yet")->setEnabled(false);menu.addSeparator();auto*clear=menu.addAction("Clear history");connect(clear,&QAction::triggered,this,[]{QSettings s;s.remove("history/entries");});menu.exec(QCursor::pos());}
void MainWindow::onVpnToggled(bool on){if(on){if(!m_warpManager->start())m_vpnButton->setChecked(false);}else m_warpManager->stop();}
void MainWindow::showMinimalHome(QWebEngineView*v){if(!v)return;v->setHtml(R"HTML(<!doctype html><html><head><meta charset=utf-8><style>*{box-sizing:border-box}html,body{height:100%;margin:0}body{background:#0f1012;color:#f2f2f4;font-family:system-ui;display:flex;align-items:center;justify-content:center}.wrap{text-align:center;width:min(760px,88vw);animation:in .65s cubic-bezier(.2,.8,.2,1)}.logo{font:900 110px/1 monospace;letter-spacing:-18px;margin-right:18px}.title{font-size:28px;margin:20px 0 8px}.sub{color:#8d929b;margin-bottom:25px}.search{display:flex;gap:10px}input{flex:1;background:#191b1f;border:1px solid #2b2e35;color:#fff;border-radius:15px;padding:16px;font-size:16px;outline:0}button{border:0;border-radius:15px;padding:0 24px;font-weight:700}@keyframes in{from{opacity:0;transform:translateY(22px) scale(.98)}to{opacity:1;transform:none}}</style></head><body><div class=wrap><div class=logo>M</div><div class=title>Minimal</div><div class=sub>A quiet browser for the web.</div><form class=search onsubmit="event.preventDefault();location.href='https://www.google.com/search?q='+encodeURIComponent(q.value)"><input id=q autofocus placeholder="Search the web or enter an address"><button>Search</button></form></div></body></html>)HTML",QUrl("about:blank"));}
void MainWindow::animateTab(QWebEngineView*v,bool){auto*a=new QPropertyAnimation(v,"windowOpacity",v);a->setDuration(220);a->setStartValue(0.0);a->setEndValue(1.0);a->start(QAbstractAnimation::DeleteWhenStopped);}
void MainWindow::animateToolbar(){ }
void MainWindow::handleDownload(QWebEngineDownloadRequest*d){if(!d)return;QString dir=QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);QString path=QFileDialog::getSaveFileName(this,"Save file",dir+"/"+d->suggestedFileName());if(path.isEmpty()){d->cancel();return;}d->setDownloadDirectory(QFileInfo(path).path());d->setDownloadFileName(QFileInfo(path).fileName());d->accept();}
