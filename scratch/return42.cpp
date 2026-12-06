#include <sys/mman.h>
#include <iostream>
#include <cstring>
#include <cstdio>
#include <cstdint>

struct Row
{
    uint64_t latency_ms;
    uint64_t status;
};

static void *make_executable(const uint8_t *code, size_t n)
{

    void *mem = mmap(nullptr, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED)
    {
        std::cerr << "mmap\n";
        return nullptr;
    }

    std::memcpy(mem, code, n);
    if (mprotect(mem, 4096, PROT_READ | PROT_EXEC) != 0)
    {
        std::cerr << "mprotect\n";
        return nullptr;
    }

    return mem;
}

int main()
{

    const uint8_t ret42[] = {0xB8, 0x2A, 0x00, 0x00, 0x00, 0xC3};
    auto f42 = reinterpret_cast<int (*)()>(make_executable(ret42, sizeof ret42));
    if (!f42)
        return 1;

    std::cout << "function -> " << f42();

    const uint8_t pred[] = {0x48, 0x83, 0x3F, 0x32, 0x7E, 0x10,
                            0x48, 0x81, 0x7F, 0x08, 0xC8, 0x00, 0x00, 0x00,
                            0x75, 0x06, 0xB8, 0x01, 0x00, 0x00, 0x00, 0xC3,
                            0x31, 0xC0, 0xC3};
    auto fp = reinterpret_cast<int (*)(const Row *)>(make_executable(pred, sizeof pred));
    if (!fp)
        return 1;

    const Row rows[] = {{120, 200}, {30, 200}, {80, 500}, {51, 200}, {50, 200}};
    const int expect[] = {1, 0, 0, 1, 0};
    int bad = 0;
    for (int i = 0; i < 5; i++)
    {
        int got = fp(&rows[i]);
        std::printf("row %d (latency=%lld status=%lld) -> %d %s\n", i,
                    (long long)rows[i].latency_ms, (long long)rows[i].status, got,
                    got == expect[i] ? "ok" : "MISMATCH");
        bad += (got != expect[i]);
    }

    return bad ? 1 : 0;
}