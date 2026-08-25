#ifndef WARPMANAGER_H
#define WARPMANAGER_H

#include <QObject>
#include <QFileInfo>
#include <QProcess>
#include <QStandardPaths>
#include <QString>
#include <QStringList>

class WarpManager final : public QObject {
    Q_OBJECT
public:
    explicit WarpManager(QObject *parent = nullptr) : QObject(parent) {}

    bool start() {
        if (m_running) return true;
        const QString cli = findCli();
        if (cli.isEmpty()) {
            emit errorOccurred(QStringLiteral("Cloudflare WARP (warp-cli) is not installed."));
            return false;
        }
        if (!run(cli, {QStringLiteral("connect")})) {
            emit errorOccurred(QStringLiteral("warp-cli connect failed. Make sure the WARP service is running."));
            return false;
        }
        m_running = true;
        emit started();
        return true;
    }

    void stop() {
        if (!m_running) return;
        const QString cli = findCli();
        if (!cli.isEmpty()) run(cli, {QStringLiteral("disconnect")});
        m_running = false;
        emit stopped();
    }

    bool isRunning() const { return m_running; }

signals:
    void started();
    void stopped();
    void errorOccurred(const QString &message);

private:
    QString findCli() const {
#ifdef Q_OS_WIN
        const QStringList paths = {
            QStringLiteral("C:/Program Files/Cloudflare/Cloudflare WARP/warp-cli.exe"),
            QStringLiteral("C:/Program Files/Cloudflare/Warp/warp-cli.exe"),
            QStandardPaths::findExecutable(QStringLiteral("warp-cli.exe"))
        };
#else
        const QStringList paths = {
            QStandardPaths::findExecutable(QStringLiteral("warp-cli")),
            QStringLiteral("/usr/bin/warp-cli"),
            QStringLiteral("/usr/local/bin/warp-cli")
        };
#endif
        for (const QString &path : paths) {
            if (!path.isEmpty() && QFileInfo::exists(path)) return path;
        }
        return {};
    }

    bool run(const QString &cli, const QStringList &args) const {
        QProcess process;
        process.start(cli, args);
        if (!process.waitForStarted(5000)) return false;
        if (!process.waitForFinished(20000)) {
            process.kill();
            process.waitForFinished(1000);
            return false;
        }
        return process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0;
    }

    bool m_running = false;
};

#endif
