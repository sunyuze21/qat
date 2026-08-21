#include "command.h"

#include <QTimer>

command &command::instance()
{
    static command dispatcher;
    return dispatcher;
}

command::command(QObject *parent)
    : QObject{parent}
{}

void command::run(int id, const QString &program, const QStringList &arguments)
{
    if (auto it = m_processes.find(id); it != m_processes.end()) {
        it.value()->kill();
        it.value()->deleteLater();
        m_processes.erase(it);
    }

    auto *process = new QProcess(this);

    connect(process, &QProcess::started, this, [this, id] {
        emit started(id);
    });

    connect(process, &QProcess::readyReadStandardOutput, this, [this, id, process] {
        emit outputReceived(id, QString::fromLocal8Bit(process->readAllStandardOutput()));
    });

    connect(process, &QProcess::readyReadStandardError, this, [this, id, process] {
        emit outputReceived(id, QString::fromLocal8Bit(process->readAllStandardError()));
    });

    connect(process, &QProcess::finished, this,
            [this, id](int exitCode, QProcess::ExitStatus exitStatus) {
                emit finished(id, exitCode, exitStatus);
                if (auto it = m_processes.find(id); it != m_processes.end()) {
                    it.value()->deleteLater();
                    m_processes.erase(it);
                }
            });

    connect(process, &QProcess::errorOccurred, this,
            [this, id, process](QProcess::ProcessError error) {
                if (error == QProcess::FailedToStart) {
                    emit errorOccurred(id, process->errorString());
                    if (auto it = m_processes.find(id); it != m_processes.end()) {
                        it.value()->deleteLater();
                        m_processes.erase(it);
                    }
                }
            });

    m_processes.insert(id, process);
    process->start(program, arguments);
}

void command::stop(int id)
{
    if (auto it = m_processes.find(id); it != m_processes.end()) {
        QProcess *process = it.value();
        process->terminate();
        QTimer::singleShot(3000, process, &QProcess::kill);
    }
}

bool command::isRunning(int id) const
{
    return m_processes.contains(id);
}

void command::write(int id, const QString &data)
{
    if (auto it = m_processes.find(id); it != m_processes.end()) {
        it.value()->write(data.toUtf8());
    }
}

void command::writeLine(int id, const QString &data)
{
    if (auto it = m_processes.find(id); it != m_processes.end()) {
        QProcess *process = it.value();
        process->write(data.toUtf8());
        process->write("\n");
    }
}
