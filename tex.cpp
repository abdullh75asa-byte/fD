// tex.cpp
#include "tex.h"
#include <wincodec.h>
#include <winhttp.h>
#include <map>
#include <vector>
#include <mutex>
#pragma comment(lib, "windowscodecs.lib")

static ID3D11Device* g_dev = nullptr;
static std::map<std::string, ID3D11ShaderResourceView*> g_cache;
static std::mutex g_mx;

void Tex::Init(ID3D11Device* d) { g_dev = d; }

static bool Download(const std::string& url, std::vector<BYTE>& out) {
    std::wstring w(url.begin(), url.end());
    HINTERNET s = WinHttpOpen(L"arya", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, nullptr, nullptr, 0);
    if (!s) return false;
    URL_COMPONENTS uc{ sizeof uc }; wchar_t host[256]{}, path[2048]{};
    uc.lpszHostName = host; uc.dwHostNameLength = 255;
    uc.lpszUrlPath = path; uc.dwUrlPathLength = 2047;
    bool ok = false;
    if (WinHttpCrackUrl(w.c_str(), 0, 0, &uc)) {
        HINTERNET c = WinHttpConnect(s, host, uc.nPort, 0);
        if (c) {
            HINTERNET r = WinHttpOpenRequest(c, L"GET", path, nullptr, nullptr, nullptr,
                uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
            if (r) {
                if (WinHttpSendRequest(r, nullptr, 0, nullptr, 0, 0, 0) && WinHttpReceiveResponse(r, nullptr)) {
                    DWORD av = 0, got = 0; BYTE buf[8192];
                    do {
                        av = 0;
                        if (!WinHttpQueryDataAvailable(r, &av) || !av) break;
                        DWORD rd = av > sizeof buf ? sizeof buf : av;
                        if (!WinHttpReadData(r, buf, rd, &got)) break;
                        out.insert(out.end(), buf, buf + got);
                    } while (av > 0);
                    ok = !out.empty();
                }
                WinHttpCloseHandle(r);
            }
            WinHttpCloseHandle(c);
        }
    }
    WinHttpCloseHandle(s);
    return ok;
}

ID3D11ShaderResourceView* Tex::Get(const std::string& url) {
    std::lock_guard<std::mutex> lk(g_mx);
    auto it = g_cache.find(url);
    if (it != g_cache.end()) return it->second;
    g_cache[url] = nullptr;                     // قفل التحميل المزدوج
    std::vector<BYTE> data;
    if (!Download(url, data) || !g_dev) return nullptr;

    IWICImagingFactory* f = nullptr;
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f));
    if (!f) return nullptr;
    IWICStream* st = nullptr; IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* fr = nullptr; IWICFormatConverter* cv = nullptr;
    f->CreateStream(&st);
    st->InitializeFromMemory(data.data(), (DWORD)data.size());
    f->CreateDecoderFromStream(st, nullptr, WICDecodeMetadataCacheOnLoad, &dec);
    if (dec) dec->GetFrame(0, &fr);
    if (fr) {
        f->CreateFormatConverter(&cv);
        if (cv) cv->Initialize(fr, GUID_WICPixelFormat32bppRGBA,
            WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom);
    }
    ID3D11ShaderResourceView* srv = nullptr;
    if (cv) {
        UINT w = 0, h = 0; cv->GetSize(&w, &h);
        std::vector<BYTE> px(w * h * 4);
        if (SUCCEEDED(cv->CopyPixels(nullptr, w * 4, (UINT)px.size(), px.data()))) {
            D3D11_TEXTURE2D_DESC d{};
            d.Width = w; d.Height = h; d.MipLevels = 1; d.ArraySize = 1;
            d.Format = DXGI_FORMAT_R8G8B8A8_UNORM; d.SampleDesc.Count = 1;
            d.Usage = D3D11_USAGE_DEFAULT; d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            D3D11_SUBRESOURCE_DATA sd{ px.data(), w * 4, 0 };
            ID3D11Texture2D* tex = nullptr;
            if (SUCCEEDED(g_dev->CreateTexture2D(&d, &sd, &tex)) && tex) {
                D3D11_SHADER_RESOURCE_VIEW_DESC vd{};
                vd.Format = d.Format; vd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
                vd.Texture2D.MipLevels = 1;
                g_dev->CreateShaderResourceView(tex, &vd, &srv);
                tex->Release();
            }
        }
        cv->Release();
    }
    if (fr) fr->Release(); if (dec) dec->Release(); if (st) st->Release(); f->Release();
    g_cache[url] = srv;
    return srv;
}