#include "filesystem.h"
#include "renderer/renderer.h"

// Output image settings
static constexpr u32 img_width = 1920;
static constexpr u32 img_height = 1080;
static constexpr const char * const filename = "output.ppm";

int main()
{
    // crt::Image ppm("Canvas", img_width, img_height);
    // crt::init(img_width, img_height);
    //
    // crt::render(ppm);
    //
    // crt::serialize(ppm, filename);
    // crt::deinit();

    auto print_vec = [](const crt::vec3f &v) {
        std::cout << '(' << v.x << ' ' << v.y << ' ' << v.z << ')';
    };

    std::cout << "Task 2:";
    std::cout << "\n1. "; print_vec(crt::cross({ 3.5f,  .0f, .0f }, { 1.75f, 3.5f, .0f }));
    std::cout << "\n2. "; print_vec(crt::cross({ 3.f,  -3.f, 1.f }, { 4.f,   9.f,  3.f }));
    std::cout << "\n3. " << crt::cross({ 3.f,  -3.f, 1.f }, { 4.f,   9.f,  3.f }).length();
    std::cout << "\n4. " << crt::cross({ 3.f,  -3.f, 1.f }, { -12.f, 12.f, 4.f }).length();
    std::cout << '\n';

    std::cout << "Task 3:";
    crt::vec3f A, B, C, norm;
    crt::vec3f area1, area2, area3;

    A = { -1.75f, -1.75f, -3.f };
    B = {  1.75f, -1.75f, -3.f };
    C = {    .0f,  1.75f, -3.f };
    area1 = crt::cross(B - A, C - A);
    norm = crt::normalize(area1);
    std::cout << "\n1. "; print_vec(norm);

    A = {  .0f, .0f, -1.f };
    B = {  1.f, .0f,  1.f };
    C = { -1.f, .0f,  1.f };
    area2 = crt::cross(B - A, C - A);
    norm = crt::normalize(area2);
    std::cout << "\n2. "; print_vec(norm);

    A = {    .56f,  1.11f,   1.23f };
    B = {    .44f, -2.368f,  -.54f };
    C = {  -1.56f,   .15f,  -1.92f };
    area3 = crt::cross(B - A, C - A);
    norm = crt::normalize(area3);
    std::cout << "\n3. "; print_vec(norm);

    std::cout << "\n4."
        << " Area 1: " << area1.length() / 2.f
        << " Area 2: " << area2.length() / 2.f
        << " Area 3: " << area3.length() / 2.f << '\n';

    return 0;
}
