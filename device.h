#ifndef DEVICE_H
#define DEVICE_H

#include <QObject>

enum class DeviceState{
    SYSTEM,
    BOOTLOADER,
    EDL,
    Unknown
};


class device : public QObject
{
    Q_OBJECT
public:
    explicit device(QObject *parent = nullptr);

    virtual QHash<QString,DeviceState> check_device() = 0;

    virtual DeviceState check_device_states(QString device_name) = 0;

signals:


};

#endif // DEVICE_H
