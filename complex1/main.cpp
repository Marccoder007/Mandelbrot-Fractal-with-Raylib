#include <iostream>
#include <cmath>
#include <complex>
#include <sstream>
#include <raylib.h>
#include <ctime>
#include "myTimer.h"

using namespace std;

template<typename T>
string comp_print(complex<T> z) {
    stringstream s = stringstream();
    s << z.real() << " + " << z.imag() << "i";
    return s.str();
}

template<typename T>
complex<T> mandelbrot_iter(const complex<T> z, const complex<T> c) {
    return z * z + c;
}


template<typename T>
float mandelbrot_divergence_check(const complex<T> c, const size_t iters) {
    complex<T> z = complex<T>(0);
    T mag2 = 0;
    for (size_t i = 0; i < iters; ++i) {
        z = mandelbrot_iter(z, c);
        mag2 = z.real() * z.real() + z.imag() * z.imag();
        //cout << "z: " << comp_print(z) << ", |z|: " << mag << endl;
        if (mag2 > 2 * 2) {
            return (float)(i + 1) / iters;
        }
    }
    return 0;
}

/// *inverts y value so the y axis points up
template<typename T>
complex<T> pixel_to_c(const int xp, const int yp, const int center_x, const int center_y, const T scale) {
    return complex<T>((xp - center_x) / scale, -(yp - center_y) / scale);
}

int main()
{
    size_t max_iterations = 256;

    int window_x, window_y;
    window_x = 1800;
    window_y = 1000;

    int center_x, center_y;
    center_x = window_x / 2;
    center_y = window_y / 2;

    double working_range_y = log(4);
    double range_x, range_y;
    range_y = exp(working_range_y);
    double scale = window_y / range_y;
    range_x = window_x / scale;

    Image buffer1;
    Texture buffer1_tex;
    RenderTexture buffer2;

    InitWindow(window_x, window_y, "Malden boi");
    SetTargetFPS(60);

    buffer1 = LoadImageFromScreen();
    buffer1_tex = LoadTextureFromImage(buffer1);

    my_timer control_timer{};
    my_timer pix_timer{};
    my_timer dr_mlb_timer{};
    stringstream timer_ss;

    while (!WindowShouldClose()) {
        Vector2 dmouse;
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            dmouse = GetMouseDelta();
            center_x += dmouse.x;
            center_y += dmouse.y;
        }
        if (IsKeyPressed(KEY_H)) {
            center_x = window_x / 2;
            center_y = window_y / 2;
        }
        working_range_y += GetMouseWheelMove();
        range_y = exp(working_range_y);
        scale = window_y / range_y;
        range_x = window_x / scale;


        BeginDrawing();
        ClearBackground(BLACK);
        complex<double> c;
        for (int i = 0; i < window_x; ++i) {
            for (int j = 0; j < window_y; ++j) {
                pix_timer.start();
                c = pixel_to_c(i, j, center_x, center_y, scale) * 2.;
                pix_timer.stop();
                pix_timer.calc_to_avr();

                dr_mlb_timer.start();
                ImageDrawPixel(&buffer1, i, j, ColorLerp(BLACK, WHITE, mandelbrot_divergence_check(c, max_iterations)));
                dr_mlb_timer.stop();
                dr_mlb_timer.calc_to_avr();

                control_timer.start();
                control_timer.stop();
                control_timer.calc_to_avr();
            }
        }
        UpdateTexture(buffer1_tex, buffer1.data);
        DrawTexture(buffer1_tex, 0, 0, WHITE);

        DrawFPS(0, 0);
        timer_ss.str(string());
        timer_ss << "Control timer: " << control_timer.av_nsec << endl \
                 << "Pixel timer (corrected): " << pix_timer.av_nsec - control_timer.av_nsec << endl \
                 << "Draw and Mandelbrot timer (corrected): " << dr_mlb_timer.av_nsec - control_timer.av_nsec << endl;
        DrawText(timer_ss.str().c_str(), 5, 30, 20, WHITE);
        EndDrawing();
    }

    return 0;
}
