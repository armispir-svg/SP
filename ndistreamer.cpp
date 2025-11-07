#include "ndistreamer.hpp"
#include <QDebug>

NDIStreamer::NDIStreamer(QObject *parent) : QObject(parent), pNDI_send(nullptr), m_streaming(false)
{
}

NDIStreamer::~NDIStreamer()
{
    stop();
}

bool NDIStreamer::start()
{
    if (m_streaming)
    {
        qWarning() << "NDI stream is already running.";
        return true;
    }

    NDIlib_send_create_t send_create;
    send_create.p_ndi_name = "SoftProjector";
    pNDI_send = NDIlib_send_create(&send_create);

    if (!pNDI_send)
    {
        qWarning() << "Failed to create NDI sender.";
        return false;
    }

    m_streaming = true;
    return true;
}

void NDIStreamer::stop()
{
    if (!m_streaming)
    {
        return;
    }

    NDIlib_send_destroy(pNDI_send);
    pNDI_send = nullptr;
    m_streaming = false;
}

void NDIStreamer::sendFrame(const QImage &frame)
{
    if (!m_streaming)
    {
        return;
    }

    NDIlib_video_frame_v2_t video_frame;
    video_frame.xres = frame.width();
    video_frame.yres = frame.height();
    video_frame.FourCC = NDIlib_FourCC_type_BGRA;
    video_frame.frame_format_type = NDIlib_frame_format_type_progressive;
    video_frame.p_data = (uint8_t *)frame.bits();
    video_frame.line_stride_in_bytes = frame.bytesPerLine();

    NDIlib_send_send_video_v2(pNDI_send, &video_frame);
}
