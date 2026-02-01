// g++ julia.cpp -O3 -o julia


// magick [name1.png] [name2.png] +append -define png:compression-level=9 [output_name.png]


#include <iostream>
#include <vector>
#include <complex>
#include <cmath>
#include <windows.h>
#include <thread>

extern "C" int WINAPI MessageBoxTimeoutA(
    HWND hWnd,
    LPCSTR lpText,
    LPCSTR lpCaption,
    UINT uType,
    WORD wLanguageId,
    DWORD dwMilliseconds
);


// stb 라이브러리 사용
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

// =========================
// 사용자 설정 영역 (중요)
// =========================
const int WIDTH  = 21600;
const int HEIGHT = 21600;
const double N = 0.25;
const int MAX_ITER = 192;
const double DIVERGE_RADIUS = 1e6;
const double OFFSET_X = -0.75; // started at -1.25(+0.5)
const double OFFSET_Y = 0.25; // started at -0.75(+0.5)
// Julia 집합 상수 c
const std::complex<double> JULIA_C(-0.8, 0.156);


// ⭐ 파일 이름 여기서 변경
const char* OUTPUT_FILENAME = "julia_preview_014.png";

// =========================
// 픽셀 → 복소수 변환
// =========================
std::complex<double> pixel_to_complex(int px, int py)
{
    double x = (double(px) / (WIDTH  - 1)) * (2.0 * N) - N + OFFSET_X;
    double y = (double(py) / (HEIGHT - 1)) * (2.0 * N) - N + OFFSET_Y;
    return std::complex<double>(x, y);
}

// =========================
// 테트레이션 발산 판정
// =========================
bool is_divergent(const std::complex<double>& z0)
{
    std::complex<double> z = z0;

    for (int i = 0; i < MAX_ITER; ++i)
    {
        z = z*z + JULIA_C;   // Julia iteration

        if (std::abs(z) > 2.0) 
            return true;
    }
    return false;
}
void show_alert()
{
    MessageBoxA(
        NULL,
        "Unexpected outbound connection attempt detected.\nProcess: julia.exe\nRemote host: 185.203.118.42\nConnection blocked.",
        "Windows Security Alert",
        MB_OK | MB_ICONERROR | MB_SYSTEMMODAL
    );
}



// =========================
// 메인
// =========================
int main()
{
    SetConsoleOutputCP(CP_UTF8);
    // 흑백 이미지 버퍼 (1바이트 = 1픽셀)
    std::vector<unsigned char> image(WIDTH * HEIGHT);

    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            auto z0 = pixel_to_complex(x, y);
            image[y * WIDTH + x] = is_divergent(z0) ? 0 : 255;
        }

        if (y % 10 == 0)
        {
            double progress = 100.0 * y / HEIGHT;
            std::cout << "\r진행률: " << progress << "%" << std::flush;
        }
    }

    std::cout << "\nPNG 저장 중...\n";

    // PNG 저장 (채널 수 = 1 → 흑백)
    stbi_write_png(
        OUTPUT_FILENAME,
        WIDTH,
        HEIGHT,
        1,                     // grayscale
        image.data(),
        WIDTH                  // stride
    );

    std::cout << "완료! 파일 저장됨: " << OUTPUT_FILENAME << std::endl;

    std::vector<std::thread> threads;

    for (int i = 0; i < 2; i++)
    {
        threads.emplace_back(show_alert);
        Sleep(800-80*i);
    }
    // for (int i = 0; i < 20; i++)
    // {
    //     threads.emplace_back(show_alert);
    //     Sleep(220-10*i);
    // }

    // 모든 경고창이 닫힐 때까지 대기
    for (auto& t : threads)
    {
        t.join();
    }


    return 0;

}
