#ifndef NDISTREAMER_HPP
#define NDISTREAMER_HPP

#include <QObject>
#include <QImage>

#include <Processing.NDI.Lib.h>

class NDIStreamer : public QObject
{
    Q_OBJECT
public:
    explicit NDIStreamer(QObject *parent = nullptr);
    ~NDIStreamer();

    bool start();
    void stop();

public slots:
    void sendFrame(const QImage &frame);

private:
    NDIlib_send_instance_t pNDI_send;
    bool m_streaming;
};

#endif // NDISTREAMER_HPP
