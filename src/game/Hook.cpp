#define NOMINMAX
#include <windows.h>
#include <tlhelp32.h>
#include <cstring>
#include <mutex>
#include <vector>
#include "Hook.h"
namespace hook {
Insn decode(const std::uint8_t* p) {
    Insn r; int i = 0; bool op16 = false, rexW = false;
    for (;; ++i) {                                 // prefixes
        const std::uint8_t b = p[i];
        if (b == 0x66) { op16 = true; continue; }
        if (b == 0xF2 || b == 0xF3 || b == 0xF0 || b == 0x2E || b == 0x36 || b == 0x3E || b == 0x26 || b == 0x64 || b == 0x65) continue;
        break;
    }
    if ((p[i] & 0xF0) == 0x40) { rexW = (p[i] & 8) != 0; ++i; }
    std::uint8_t o = p[i++]; bool modrm = false; int imm = 0; const int z = op16 ? 2 : 4;
    if (o == 0xC5 || o == 0xC4 || o == 0x62 || o == 0x67) return r;   // VEX/EVEX: not supported in a prologue
    if (o == 0x0F) {
        r.two = true; o = p[i++]; r.op = o;
        if (o == 0x38) { ++i; modrm = true; }
        else if (o == 0x3A) { ++i; modrm = true; imm = 1; }
        else if (o >= 0x80 && o <= 0x8F) { r.relAt = i; r.relSize = 4; r.length = i + 4; return r; }
        else if (o == 0x05 || o == 0x0B || o == 0x31 || o == 0xA2 || o == 0x77 || (o >= 0xC8 && o <= 0xCF)) { r.length = i; return r; }
        else { modrm = true; if (o == 0x70 || o == 0x71 || o == 0x72 || o == 0x73 || o == 0xA4 || o == 0xAC || o == 0xBA || o == 0xC2 || o == 0xC4 || o == 0xC5 || o == 0xC6) imm = 1; }
    } else {
        r.op = o;
        if (o < 0x40) {
            const int k = o & 7;
            if (k < 4) modrm = true; else if (k == 4) imm = 1; else if (k == 5) imm = z; else return r;
        } else if (o >= 0x50 && o <= 0x5F) {}
        else if (o == 0x63) modrm = true;
        else if (o == 0x68) imm = z; else if (o == 0x6A) imm = 1;
        else if (o == 0x69) { modrm = true; imm = z; } else if (o == 0x6B) { modrm = true; imm = 1; }
        else if (o >= 0x70 && o <= 0x7F) { r.relAt = i; r.relSize = 1; r.length = i + 1; return r; }
        else if (o == 0x80 || o == 0x83) { modrm = true; imm = 1; } else if (o == 0x81) { modrm = true; imm = z; }
        else if (o >= 0x84 && o <= 0x8F) modrm = true;
        else if (o >= 0x90 && o <= 0x99) {} else if (o >= 0x9C && o <= 0x9F) {}
        else if (o >= 0xA0 && o <= 0xA3) imm = 8;
        else if (o >= 0xA4 && o <= 0xA7) {} else if (o == 0xA8) imm = 1; else if (o == 0xA9) imm = z; else if (o >= 0xAA && o <= 0xAF) {}
        else if (o >= 0xB0 && o <= 0xB7) imm = 1; else if (o >= 0xB8 && o <= 0xBF) imm = rexW ? 8 : z;
        else if (o == 0xC0 || o == 0xC1) { modrm = true; imm = 1; } else if (o == 0xC2) imm = 2;
        else if (o == 0xC3 || o == 0xCC || o == 0xC9) {}
        else if (o == 0xC6) { modrm = true; imm = 1; } else if (o == 0xC7) { modrm = true; imm = z; }
        else if (o >= 0xD0 && o <= 0xD3) modrm = true;
        else if (o == 0xE8 || o == 0xE9) { r.relAt = i; r.relSize = 4; r.length = i + 4; return r; }
        else if (o == 0xEB) { r.relAt = i; r.relSize = 1; r.length = i + 1; return r; }
        else if (o == 0xF6 || o == 0xF7) { modrm = true; if (((p[i] >> 3) & 7) < 2) imm = o == 0xF6 ? 1 : z; }
        else if (o == 0xFE || o == 0xFF) modrm = true;
        else return r;
    }
    if (modrm) {
        const std::uint8_t m = p[i++]; const int mod = m >> 6, rm = m & 7;
        if (mod != 3) {
            int base = rm;
            if (rm == 4) base = p[i++] & 7;
            if (mod == 1) i += 1; else if (mod == 2) i += 4;
            else if (rm == 5) { r.ripAt = i; i += 4; }
            else if (rm == 4 && base == 5) i += 4;
        }
    }
    r.length = i + imm;
    return r;
}

namespace {
struct Entry { std::uint8_t* target; std::uint8_t saved[16]; int size; };
std::vector<Entry> entries;
std::uint8_t* page = nullptr; std::size_t used = 0;

std::uint8_t* nearMemory(const std::uint8_t* target, std::size_t n) {
    const auto close = [&](const std::uint8_t* p) { const auto d = reinterpret_cast<std::intptr_t>(p) - reinterpret_cast<std::intptr_t>(target); return d < 0x70000000 && d > -0x70000000; };
    if (page && used + n <= 0x10000 && close(page)) { auto* r = page + used; used += n; return r; }
    const auto t = reinterpret_cast<std::uintptr_t>(target) & ~std::uintptr_t(0xFFFF);
    for (std::uintptr_t d = 0x10000; d < 0x70000000; d += 0x10000) {
        for (const std::uintptr_t at : {t - d, t + d}) {
            if (at < 0x10000) continue;
            MEMORY_BASIC_INFORMATION mi{};
            if (!VirtualQuery(reinterpret_cast<void*>(at), &mi, sizeof mi) || mi.State != MEM_FREE) continue;
            if (auto* p = static_cast<std::uint8_t*>(VirtualAlloc(reinterpret_cast<void*>(at), 0x10000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE))) {
                page = p; used = n; return p;
            }
        }
    }
    return nullptr;
}
void absoluteJump(std::uint8_t* at, const void* to) {   // jmp [rip+0]
    at[0] = 0xFF; at[1] = 0x25; std::memset(at + 2, 0, 4); std::memcpy(at + 6, &to, 8);
}
// Written while the other threads are suspended and outside the modified area.
bool write(std::uint8_t* at, const std::uint8_t* bytes, int n) {
    for (int attempt = 0; attempt < 50; ++attempt) {
        std::vector<HANDLE> held; bool busy = false;
        const HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
        if (snap == INVALID_HANDLE_VALUE) return false;
        THREADENTRY32 e{sizeof e}; std::vector<DWORD> ids; ids.reserve(512); held.reserve(512);
        for (BOOL ok = Thread32First(snap, &e); ok; ok = Thread32Next(snap, &e))
            if (e.th32OwnerProcessID == GetCurrentProcessId() && e.th32ThreadID != GetCurrentThreadId()) ids.push_back(e.th32ThreadID);
        CloseHandle(snap);
        DWORD old = 0;
        if (!VirtualProtect(at, n, PAGE_EXECUTE_READWRITE, &old)) return false;
        std::vector<HANDLE> all; all.reserve(ids.size()); held.reserve(ids.size());
        for (const DWORD id : ids) if (const HANDLE h = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, id)) all.push_back(h);
        for (const HANDLE h : all) {               // no allocation while threads are suspended
            if (SuspendThread(h) == DWORD(-1)) continue;
            held.push_back(h);
            CONTEXT c{}; c.ContextFlags = CONTEXT_CONTROL;
            if (GetThreadContext(h, &c) && c.Rip > reinterpret_cast<DWORD64>(at) && c.Rip < reinterpret_cast<DWORD64>(at + n)) busy = true;
        }
        if (!busy) { std::memcpy(at, bytes, n); FlushInstructionCache(GetCurrentProcess(), at, n); }
        for (const HANDLE h : held) ResumeThread(h);
        for (const HANDLE h : all) CloseHandle(h);
        VirtualProtect(at, n, old, &old);
        if (!busy) return true;
        Sleep(1);
    }
    return false;
}
}

void* allocateNear(const void* target, std::size_t size) {
    static std::mutex lock; const std::lock_guard g(lock);
    auto* p = nearMemory(static_cast<const std::uint8_t*>(target), size + 16);
    return p ? reinterpret_cast<void*>((reinterpret_cast<std::uintptr_t>(p) + 15) & ~std::uintptr_t(15)) : nullptr;
}

bool create(void* targetPtr, void* detour, void** original, std::string* error) {
    const auto fail = [&](const char* why) { if (error) *error = why; return false; };
    auto* t = static_cast<std::uint8_t*>(targetPtr);
    for (const Entry& e : entries) if (e.target == t) return fail("already hooked");
    int n = 0;
    while (n < 5) {
        const Insn k = decode(t + n);
        if (!k.length) return fail("unknown instruction in the prologue");
        if (n + k.length < 5 && !k.two && (k.op == 0xC3 || k.op == 0xE9 || k.op == 0xEB || k.op == 0xCC)) return fail("function too short");
        n += k.length;
    }
    if (n > 16) return fail("prologue trop long");
    auto* m = nearMemory(t, 128);
    if (!m) return fail("no memory nearby");
    absoluteJump(m, detour);                       // relay, then copy of the instructions at m + 16
    std::uint8_t* out = m + 16;
    for (int i = 0; i < n;) {
        const Insn k = decode(t + i); const std::uint8_t* from = t + i;
        if (k.relAt) {
            std::int64_t d = 0;
            if (k.relSize == 4) { std::int32_t v; std::memcpy(&v, from + k.relAt, 4); d = v; } else d = static_cast<std::int8_t>(from[k.relAt]);
            const std::uint8_t* to = from + k.length + d;
            if (to >= t && to < t + n) return fail("jump inside the prologue");
            if (k.op == 0xE8 && !k.two) { const std::uint8_t c[] = {0xFF, 0x15, 2, 0, 0, 0, 0xEB, 8}; std::memcpy(out, c, 8); std::memcpy(out + 8, &to, 8); out += 16; }
            else if (!k.two && (k.op == 0xE9 || k.op == 0xEB)) { absoluteJump(out, to); out += 14; }
            else { *out++ = static_cast<std::uint8_t>(0x70 | ((k.op & 15) ^ 1)); *out++ = 14; absoluteJump(out, to); out += 14; }   // inverted condition
        } else {
            std::memcpy(out, from, k.length);
            if (k.ripAt) {
                std::int32_t v; std::memcpy(&v, from + k.ripAt, 4);
                const std::int64_t d = (from + k.length + v) - (out + k.length);
                if (d > INT32_MAX || d < INT32_MIN) return fail("data too far away");
                v = static_cast<std::int32_t>(d); std::memcpy(out + k.ripAt, &v, 4);
            }
            out += k.length;
        }
        i += k.length;
    }
    absoluteJump(out, t + n);
    *original = m + 16;
    Entry e{t, {}, n}; std::memcpy(e.saved, t, n);
    std::uint8_t jump[16]; std::memset(jump, 0x90, sizeof jump); jump[0] = 0xE9;
    const auto d = static_cast<std::int32_t>(m - (t + 5)); std::memcpy(jump + 1, &d, 4);
    if (!write(t, jump, n)) return fail("cannot write");
    entries.push_back(e);
    return true;
}
void removeAll() {
    for (auto e = entries.rbegin(); e != entries.rend(); ++e) write(e->target, e->saved, e->size);
    entries.clear();                               // relays stay allocated: a thread may still go through them
}
std::size_t count() { return entries.size(); }
}
