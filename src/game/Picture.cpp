#define NOMINMAX
#include <windows.h>
#include <wincodec.h>
#include <algorithm>
#include <cstring>
#include <filesystem>
#include "Picture.h"
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "shlwapi.lib")
#include <shlwapi.h>
namespace game::picture {
namespace {
template <class T> struct Com {
    T* p = nullptr; Com() = default; Com(const Com&) = delete; Com& operator=(const Com&) = delete; ~Com() { if (p) p->Release(); }
    T** operator&() { return &p; } T* operator->() const { return p; } explicit operator bool() const { return p; }
};
struct Session { bool owned; Session() : owned(SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {} ~Session() { if (owned) CoUninitialize(); } };   // already initialized another way: good enough
bool factory(Com<IWICImagingFactory>& f) { return SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f))); }
std::optional<sdk::Image> pixels(IWICImagingFactory* f, IWICBitmapSource* source) {
    Com<IWICFormatConverter> c; UINT w = 0, h = 0;
    if (FAILED(f->CreateFormatConverter(&c)) || FAILED(c->Initialize(source, GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) || FAILED(c->GetSize(&w, &h))) return std::nullopt;
    if (!w || !h || w > 8192 || h > 8192) return std::nullopt;
    sdk::Image out; out.width = static_cast<int>(w); out.height = static_cast<int>(h); out.pixels.resize(std::size_t(w) * h * 4);
    if (FAILED(c->CopyPixels(nullptr, w * 4, static_cast<UINT>(out.pixels.size()), out.pixels.data()))) return std::nullopt;
    return out;
}
int number(IWICMetadataQueryReader* m, const wchar_t* name) {
    PROPVARIANT v; PropVariantInit(&v); int out = 0;
    if (m && SUCCEEDED(m->GetMetadataByName(name, &v))) out = v.vt == VT_UI2 ? v.uiVal : v.vt == VT_UI1 ? v.bVal : 0;
    PropVariantClear(&v); return out;
}
}
std::optional<sdk::Image> decode(std::span<const std::uint8_t> file) {
    const Session session; Com<IWICImagingFactory> f; Com<IStream> s; Com<IWICBitmapDecoder> d; Com<IWICBitmapFrameDecode> frame;
    if (file.empty() || !factory(f)) return std::nullopt;
    s.p = SHCreateMemStream(file.data(), static_cast<UINT>(file.size()));
    if (!s || FAILED(f->CreateDecoderFromStream(s.p, nullptr, WICDecodeMetadataCacheOnDemand, &d)) || FAILED(d->GetFrame(0, &frame))) return std::nullopt;
    return pixels(f.p, frame.p);
}
bool savePng(const std::string& path, const sdk::Image& image) {
    const Session session; Com<IWICImagingFactory> f; Com<IWICStream> s; Com<IWICBitmapEncoder> e; Com<IWICBitmapFrameEncode> frame; Com<IWICBitmap> source;
    const UINT w = static_cast<UINT>(image.width), h = static_cast<UINT>(image.height); WICPixelFormatGUID format = GUID_WICPixelFormat32bppBGRA;
    if (!w || !h || image.pixels.size() < std::size_t(w) * h * 4 || !factory(f)) return false;
    if (FAILED(f->CreateBitmapFromMemory(w, h, GUID_WICPixelFormat32bppRGBA, w * 4, w * h * 4, const_cast<BYTE*>(image.pixels.data()), &source)) || FAILED(f->CreateStream(&s))) return false;
    if (FAILED(s->InitializeFromFilename(std::filesystem::path(path).c_str(), GENERIC_WRITE)) || FAILED(f->CreateEncoder(GUID_ContainerFormatPng, nullptr, &e))) return false;
    return SUCCEEDED(e->Initialize(s.p, WICBitmapEncoderNoCache)) && SUCCEEDED(e->CreateNewFrame(&frame, nullptr)) && SUCCEEDED(frame->Initialize(nullptr)) && SUCCEEDED(frame->SetSize(w, h))
        && SUCCEEDED(frame->SetPixelFormat(&format)) && SUCCEEDED(frame->WriteSource(source.p, nullptr)) && SUCCEEDED(frame->Commit()) && SUCCEEDED(e->Commit());
}
std::optional<sdk::Image> embedded(const std::string& name) {
    HMODULE own = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(&embedded), &own);
    std::string id = name; std::replace(id.begin(), id.end(), '/', '_');
    const HRSRC r = FindResourceA(own, id.c_str(), MAKEINTRESOURCEA(10)); if (!r) return std::nullopt;
    const HGLOBAL g = LoadResource(own, r); const void* p = g ? LockResource(g) : nullptr;
    return p ? decode({static_cast<const std::uint8_t*>(p), SizeofResource(own, r)}) : std::nullopt;
}
std::vector<Frame> animation(const std::wstring& path) {
    std::vector<Frame> out; const Session session; Com<IWICImagingFactory> f; Com<IWICBitmapDecoder> d; UINT count = 0;
    if (!factory(f) || FAILED(f->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &d)) || FAILED(d->GetFrameCount(&count))) return out;
    Com<IWICMetadataQueryReader> global; d->GetMetadataQueryReader(&global);
    int width = number(global.p, L"/logscrdesc/Width"), height = number(global.p, L"/logscrdesc/Height");
    std::vector<std::uint8_t> canvas, before;
    for (UINT i = 0; i < std::min(count, 1024u); ++i) {
        Com<IWICBitmapFrameDecode> frame; Com<IWICMetadataQueryReader> m;
        if (FAILED(d->GetFrame(i, &frame))) break;
        frame->GetMetadataQueryReader(&m); const auto part = pixels(f.p, frame.p); if (!part) break;
        const int left = number(m.p, L"/imgdesc/Left"), top = number(m.p, L"/imgdesc/Top"), disposal = number(m.p, L"/grctlext/Disposal"), delay = number(m.p, L"/grctlext/Delay");
        if (canvas.empty()) { width = std::max(width, part->width); height = std::max(height, part->height); if (width > 4096 || height > 4096) break; canvas.assign(std::size_t(width) * height * 4, 0); }
        before = canvas;
        for (int y = 0; y < part->height && top + y < height; ++y) for (int x = 0; x < part->width && left + x < width; ++x) {
            const std::uint8_t* p = &part->pixels[(std::size_t(y) * part->width + x) * 4];
            if (p[3]) std::memcpy(&canvas[(std::size_t(top + y) * width + left + x) * 4], p, 4);
        }
        out.push_back({{width, height, canvas}, delay * 10});
        if (disposal == 3) canvas = before;        // back to the previous frame
        else if (disposal == 2) for (int y = 0; y < part->height && top + y < height; ++y) std::fill_n(&canvas[(std::size_t(top + y) * width + std::min(left, width - 1)) * 4], std::size_t(std::max(0, std::min(part->width, width - left))) * 4, std::uint8_t(0));
    }
    return out;
}
}
