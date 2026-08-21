#ifndef COMMAND_H
#define COMMAND_H

#include <QHash>
#include <QObject>
#include <QProcess>

class command : public QObject
{
    Q_OBJECT
public:
    static command &instance();

    Q_INVOKABLE void run(int id, const QString &program, const QStringList &arguments = {});

    Q_INVOKABLE void stop(int id);

    Q_INVOKABLE bool isRunning(int id) const;

    Q_INVOKABLE void write(int id, const QString &data);

    Q_INVOKABLE void writeLine(int id, const QString &data);

signals:
    void started(int id);
    void outputReceived(int id, const QString &output);
    void finished(int id, int exitCode, QProcess::ExitStatus exitStatus);
    void errorOccurred(int id, const QString &errorString);

private:
    explicit command(QObject *parent = nullptr);

    QHash<int, QProcess *> m_processes;
};

#endif // COMMAND_H
