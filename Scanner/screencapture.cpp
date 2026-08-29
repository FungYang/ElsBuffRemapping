#include "screencapture.h"
#include <QDebug>

ComPtr<ID3D11Device> ScreenCapture::s_device;
ComPtr<ID3D11DeviceContext> ScreenCapture::s_context;
ComPtr<IDXGIOutputDuplication> ScreenCapture::s_duplication;
ComPtr<ID3D11Texture2D> ScreenCapture::s_staging;

QSize ScreenCapture::s_stagingSize;
QRect ScreenCapture::s_desktopRect;
bool ScreenCapture::s_ready = false;

QHash<QRect, QImage> ScreenCapture::s_cache;

// =========================================================
// INIT
// =========================================================

bool ScreenCapture::ensureInit()
{
    if(s_ready)
        return true;

    return reinit();
}

bool ScreenCapture::reinit()
{
    s_ready = false;
    s_staging.Reset();
    s_duplication.Reset();
    s_context.Reset();
    s_device.Reset();
    s_stagingSize = QSize();
    s_cache.clear();

    D3D_FEATURE_LEVEL featureLevel;

    HRESULT hr =
        D3D11CreateDevice(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            0,
            nullptr,
            0,
            D3D11_SDK_VERSION,
            s_device.GetAddressOf(),
            &featureLevel,
            s_context.GetAddressOf()
            );

    if(FAILED(hr))
    {
        qDebug() << "ScreenCapture: D3D11CreateDevice failed:" << Qt::hex << hr;
        return false;
    }

    ComPtr<IDXGIDevice> dxgiDevice;
    hr = s_device.As(&dxgiDevice);
    if(FAILED(hr))
        return false;

    ComPtr<IDXGIAdapter> adapter;
    hr = dxgiDevice->GetAdapter(adapter.GetAddressOf());
    if(FAILED(hr))
        return false;

    ComPtr<IDXGIOutput> output;
    hr = adapter->EnumOutputs(0, output.GetAddressOf());
    if(FAILED(hr))
    {
        qDebug() << "ScreenCapture: EnumOutputs failed:" << Qt::hex << hr;
        return false;
    }

    DXGI_OUTPUT_DESC desc;
    hr = output->GetDesc(&desc);
    if(SUCCEEDED(hr))
    {
        s_desktopRect =
            QRect(
                desc.DesktopCoordinates.left,
                desc.DesktopCoordinates.top,
                desc.DesktopCoordinates.right - desc.DesktopCoordinates.left,
                desc.DesktopCoordinates.bottom - desc.DesktopCoordinates.top
                );
    }

    ComPtr<IDXGIOutput1> output1;
    hr = output.As(&output1);
    if(FAILED(hr))
        return false;

    hr = output1->DuplicateOutput(
        s_device.Get(),
        s_duplication.GetAddressOf()
        );

    if(FAILED(hr))
    {
        qDebug() << "ScreenCapture: DuplicateOutput failed:" << Qt::hex << hr;
        return false;
    }

    s_ready = true;
    return true;
}

bool ScreenCapture::ensureStaging(const QSize &size)
{
    if(s_staging && s_stagingSize == size)
        return true;

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = size.width();
    desc.Height = size.height();
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_STAGING;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;

    s_staging.Reset();

    HRESULT hr =
        s_device->CreateTexture2D(
            &desc,
            nullptr,
            s_staging.GetAddressOf()
            );

    if(FAILED(hr))
    {
        qDebug() << "ScreenCapture: CreateTexture2D (staging) failed:" << Qt::hex << hr;
        s_stagingSize = QSize();
        return false;
    }

    s_stagingSize = size;
    return true;
}

// =========================================================
// CATTURA
// =========================================================

QImage ScreenCapture::grabRegionInternal(const QRect &rect)
{
    if(rect.isNull() || rect.isEmpty())
        return QImage();

    if(!ensureInit())
        return s_cache.value(rect);

    ComPtr<IDXGIResource> desktopResource;
    DXGI_OUTDUPL_FRAME_INFO frameInfo = {};

    HRESULT hr =
        s_duplication->AcquireNextFrame(
            0,
            &frameInfo,
            desktopResource.GetAddressOf()
            );

    if(hr == DXGI_ERROR_WAIT_TIMEOUT)
    {
        // Nulla e' cambiato: riusiamo la cache per questo rect,
        // se esiste gia'.
        return s_cache.value(rect);
    }

    if(hr == DXGI_ERROR_ACCESS_LOST)
    {
        reinit();
        return s_cache.value(rect);
    }

    if(FAILED(hr))
    {
        qDebug() << "ScreenCapture: AcquireNextFrame failed:" << Qt::hex << hr;
        return s_cache.value(rect);
    }

    ComPtr<ID3D11Texture2D> desktopTexture;
    hr = desktopResource.As(&desktopTexture);

    if(FAILED(hr))
    {
        s_duplication->ReleaseFrame();
        return s_cache.value(rect);
    }

    if(!ensureStaging(rect.size()))
    {
        s_duplication->ReleaseFrame();
        return s_cache.value(rect);
    }

    D3D11_BOX srcBox;
    srcBox.left   = static_cast<UINT>(rect.left());
    srcBox.top    = static_cast<UINT>(rect.top());
    srcBox.front  = 0;
    srcBox.right  = static_cast<UINT>(rect.left() + rect.width());
    srcBox.bottom = static_cast<UINT>(rect.top() + rect.height());
    srcBox.back   = 1;

    s_context->CopySubresourceRegion(
        s_staging.Get(),
        0,
        0, 0, 0,
        desktopTexture.Get(),
        0,
        &srcBox
        );

    D3D11_MAPPED_SUBRESOURCE mapped;
    hr = s_context->Map(
        s_staging.Get(),
        0,
        D3D11_MAP_READ,
        0,
        &mapped
        );

    if(FAILED(hr))
    {
        s_duplication->ReleaseFrame();
        return s_cache.value(rect);
    }

    QImage image(
        rect.width(),
        rect.height(),
        QImage::Format_ARGB32
        );

    const uchar *src = static_cast<const uchar *>(mapped.pData);

    for(int y = 0; y < rect.height(); y++)
    {
        memcpy(
            image.scanLine(y),
            src + y * mapped.RowPitch,
            static_cast<size_t>(rect.width()) * 4
            );
    }

    s_context->Unmap(s_staging.Get(), 0);
    s_duplication->ReleaseFrame();

    s_cache.insert(rect, image);

    return image;
}

// =========================================================
// API PUBBLICA (firme invariate)
// =========================================================

QImage ScreenCapture::captureScreen(QScreen *screen)
{
    if(!screen)
        return QImage();

    if(!ensureInit())
        return QImage();

    // Nota: usa sempre il monitor "output 0" della Desktop
    // Duplication (di norma il primario), a prescindere dallo
    // QScreen passato. Se lavori multi-monitor con schermi
    // non primari, va estesa l'enumerazione degli output.
    return grabRegionInternal(s_desktopRect);
}

QImage ScreenCapture::captureRegion(QScreen *screen, const QRect &area)
{
    Q_UNUSED(screen);

    return grabRegionInternal(area);
}

QImage ScreenCapture::crop(const QImage &image, const QRect &area)
{
    if(image.isNull())
        return QImage();

    QRect validArea =
        area.intersected(
            image.rect()
            );

    return image.copy(validArea);
}