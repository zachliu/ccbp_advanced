// --------------------------------------------------------------------------
// main.cpp — 3D Magnetic Field Visualization (Linux/SDL2 port)
//
// Original: Ph3DSys by Mars, Sept-Oct 2003, Borland C++ Builder 6 + VCL
// Ported:   SDL2 + OpenGL (legacy) + Dear ImGui
//
// Simulates the magnetic field around a rectangular current loop using
// the Biot-Savart law, displayed as a 3D surface.
// --------------------------------------------------------------------------

#include <SDL2/SDL.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_opengl2.h"

#include "ph3dfunc.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define PI 3.1415926535f

// ==========================================================================
// Physics globals — preserved from the original MainFunc.cpp
// ==========================================================================

static int   move_mode = 1;        // 0 = auto-rotate, 1 = static
static float rquad1    = -20.0f;   // rotation around Y
static float rquad3    = 0.0f;     // rotation around Z
static float trans     = 130.0f;   // camera distance (translate X in rotated frame)
static float t_anim    = 0.0f;     // animation time

static int   cartoon   = 1;        // 0 = polar/circular, 1 = rectangular grid

// Physics parameters
static float R_param  = 17.0f;     // Loop radius
static int   de       = 27;        // Angular divisions
static float I_param  = 250000.0f; // Current
static float Uo       = 1.26e-6f;  // Permeability of free space
static float A_param  = 10.0f;     // Scaling factor

// Viewing position offsets
static int Xx = 0, Yy = 0, Zz = -20;

// Forward declaration
static float fz(float x, float y);

// ==========================================================================
// Mesh cache — recompute only when physics parameters change
// ==========================================================================

static POINT3F cached_rect[69][69];   // cartoon==1 rectangular grid
static POINT3F cached_polar[43][43];  // cartoon==0 polar grid
static bool    mesh_dirty = true;     // flag: need recompute

// Snapshot of params used to detect changes
static float prev_R = -1, prev_A = -1, prev_I = -1;
static int   prev_cartoon = -1;

static void check_mesh_dirty()
{
    if (R_param != prev_R || A_param != prev_A ||
        I_param != prev_I || cartoon != prev_cartoon) {
        mesh_dirty = true;
        prev_R = R_param;
        prev_A = A_param;
        prev_I = I_param;
        prev_cartoon = cartoon;
    }
}

static void compute_rect_mesh()
{
    float xx1, yy1;
    for (int i1 = 0; i1 < 69; i1++) {
        for (int j1 = 0; j1 < 69; j1++) {
            cached_rect[i1][j1].x = -34 + i1;
            cached_rect[i1][j1].y = -34 + j1;
            if (A_param != 0) {
                xx1 = (cached_rect[i1][j1].x) / A_param;
                yy1 = (cached_rect[i1][j1].y) / A_param;
            }
            if (xx1 < 0) xx1 = -xx1;
            if (yy1 < 0) yy1 = -yy1;

            if ((xx1 >= 0 && xx1 < 0.85f) && (yy1 >= 0 && yy1 < 0.8f)) {
                cached_rect[i1][j1].z = fz(xx1, yy1);
            } else if (xx1 > 1.2f || yy1 > 1.22f) {
                cached_rect[i1][j1].z = fz(xx1, yy1);
            } else if (xx1 > 0.85f && xx1 < 1.2f) {
                cached_rect[i1][j1].z = fz(0.8f, yy1);
            } else {
                cached_rect[i1][j1].z = fz(xx1, 0.8f);
            }
            if (xx1 > 0.85f && xx1 < 1.2f && yy1 > 0.85f && yy1 < 1.22f) {
                cached_rect[i1][j1].z = fz(0.8f, 0.8f);
            }
        }
    }
}

static void compute_polar_mesh()
{
    for (int i = 0; i < 43; i++) {
        for (int j = 0; j < 43; j++) {
            float an = 0, pp1 = 0, bb1 = 0, qq1 = 0, ww1 = 0, sum = 0;
            float pp2 = 0, bb2 = 0, qq2 = 0, ww2 = 0;

            cached_polar[i][j].x = 2.6f * (-15 + j) * cosf((2 * PI * (-15 + i) / de));
            cached_polar[i][j].y = 2.6f * (-15 + j) * sinf((2 * PI * (-15 + i) / de));

            if (((cached_polar[i][j].x) * (cached_polar[i][j].x) + (cached_polar[i][j].y) * (cached_polar[i][j].y)) < (R_param) * (R_param)) {
                for (int jj = 0; jj < 30; jj++) {
                    qq1 = -(cached_polar[i][j].y) * R_param * sinf(an * PI / 180) - (cached_polar[i][j].x) * R_param * cosf(an * PI / 180) + R_param * R_param;
                    ww1 = (((cached_polar[i][j].x) - R_param * cosf(an * PI / 180)) * ((cached_polar[i][j].x) - R_param * cosf(an * PI / 180)) + ((cached_polar[i][j].y) - R_param * sinf(an * PI / 180)) * ((cached_polar[i][j].y) - R_param * sinf(an * PI / 180)));
                    pp1 = powf(ww1, 1.5f);
                    if (pp1 != 0)
                        bb1 = qq1 / pp1;

                    qq2 = -(cached_polar[i][j].y) * R_param * sinf((an + 12) * PI / 180) - (cached_polar[i][j].x) * R_param * cosf((an + 12) * PI / 180) + R_param * R_param;
                    ww2 = (((cached_polar[i][j].x) - R_param * cosf((an + 12) * PI / 180)) * ((cached_polar[i][j].x) - R_param * cosf((an + 12) * PI / 180)) + ((cached_polar[i][j].y) - R_param * sinf((an + 12) * PI / 180)) * ((cached_polar[i][j].y) - R_param * sinf((an + 12) * PI / 180)));
                    pp2 = powf(ww2, 1.5f);
                    if (pp2 != 0)
                        bb2 = qq2 / pp2;

                    sum = (sum + (bb1 + bb2) * 6);
                    if (sum >= 65) sum = 65;

                    an = an + 12;
                }
            } else if (((cached_polar[i][j].x) * (cached_polar[i][j].x) + (cached_polar[i][j].y) * (cached_polar[i][j].y)) > (R_param) * (R_param)) {
                for (int jj = 0; jj < 30; jj++) {
                    qq1 = -(cached_polar[i][j].y) * R_param * sinf(an * PI / 180) - (cached_polar[i][j].x) * R_param * cosf(an * PI / 180) + R_param * R_param;
                    ww1 = (((cached_polar[i][j].x) - R_param * cosf(an * PI / 180)) * ((cached_polar[i][j].x) - R_param * cosf(an * PI / 180)) + ((cached_polar[i][j].y) - R_param * sinf(an * PI / 180)) * ((cached_polar[i][j].y) - R_param * sinf(an * PI / 180)));
                    pp1 = powf(ww1, 1.5f);
                    if (pp1 != 0)
                        bb1 = qq1 / pp1;

                    qq2 = -(cached_polar[i][j].y) * R_param * sinf((an + 12) * PI / 180) - (cached_polar[i][j].x) * R_param * cosf((an + 12) * PI / 180) + R_param * R_param;
                    ww2 = (((cached_polar[i][j].x) - R_param * cosf((an + 12) * PI / 180)) * ((cached_polar[i][j].x) - R_param * cosf((an + 12) * PI / 180)) + ((cached_polar[i][j].y) - R_param * sinf((an + 12) * PI / 180)) * ((cached_polar[i][j].y) - R_param * sinf((an + 12) * PI / 180)));
                    pp2 = powf(ww2, 1.5f);
                    if (pp2 != 0)
                        bb2 = qq2 / pp2;

                    sum = sum + (bb1 + bb2) * 6;
                    if (sum <= -35) sum = -55;

                    an = an + 12;
                }
            }
            cached_polar[i][j].z = ((Uo * (10 * I_param)) / (4 * PI)) * sum;
        }
    }
}

// ==========================================================================
// fz() — Biot-Savart integration for rectangular current loop
// Ported verbatim from the original.
// ==========================================================================

static float fz(float x, float y)
{
    float q1, w1, b1, f1;
    float sum1 = 0;
    int i;

    for (i = -45; i <= 45; i += 10) {
        q1 = (1 - x) / (cosf(i * PI / 180) * cosf(i * PI / 180));
        w1 = (x - 1) * (x - 1) + (y - tanf(i * PI / 180)) * (y - tanf(i * PI / 180));
        b1 = powf(w1, 1.5f);
        if (b1 != 0)
            f1 = q1 / b1;
        if (i == -45 || i == 40) {
            sum1 = sum1 + f1 / 2;
            continue;
        }
        sum1 = sum1 + f1;
    }

    for (i = 45; i <= 135; i += 10) {
        q1 = (1 + y) / (sinf(i * PI / 180) * sinf(i * PI / 180));
        w1 = (y - 1) * (y - 1) + (x - 1 / (tanf(i * PI / 180))) * (x - 1 / (tanf(i * PI / 180)));
        b1 = powf(w1, 1.5f);
        if (b1 != 0)
            f1 = q1 / b1;
        if (i == 45 || i == 135) {
            sum1 = sum1 + f1 / 2;
            continue;
        }
        sum1 = sum1 + f1;
    }

    for (i = 135; i <= 225; i += 10) {
        q1 = (1 + x) / (cosf(i * PI / 180) * cosf(i * PI / 180));
        w1 = (x - 1) * (x - 1) + (y + tanf(i * PI / 180)) * (y + tanf(i * PI / 180));
        b1 = powf(w1, 1.5f);
        if (b1 != 0)
            f1 = q1 / b1;
        if (i == 135 || i == 225) {
            sum1 = sum1 + f1 / 2;
            continue;
        }
        sum1 = sum1 + f1;
    }

    for (i = 225; i <= 315; i += 15) {
        q1 = (1 - y) / (sinf(i * PI / 180) * sinf(i * PI / 180));
        w1 = (y + 1) * (y + 1) + (x - 1 / (tanf(i * PI / 180))) * (x - 1 / (tanf(i * PI / 180)));
        b1 = powf(w1, 1.5f);
        if (b1 != 0)
            f1 = q1 / b1;
        if (i == 225 || i == 315) {
            sum1 = sum1 + f1 / 2;
            continue;
        }
        sum1 = sum1 + f1;
    }

    sum1 = (Uo * (10 * I_param) / (40 * PI)) * sum1;
    return sum1;
}

// ==========================================================================
// OpenGL init / resize — matching original OpenGLAPPanelInit/Resize
// ==========================================================================

static void gl_init()
{
    glShadeModel(GL_SMOOTH);
    glClearColor(0, 0, 0, 1.0f);
    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glDepthFunc(GL_LEQUAL);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
}

static void gl_resize(int w, int h)
{
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(10.0, (GLfloat)w / (GLfloat)h, 0.1, 2000.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ==========================================================================
// render_scene() — ported from OpenGLAPPanelPaint
// ==========================================================================

static void render_scene()
{
    // Recompute mesh only when physics parameters change
    check_mesh_dirty();
    if (mesh_dirty) {
        if (cartoon == 1) compute_rect_mesh();
        if (cartoon == 0) compute_polar_mesh();
        mesh_dirty = false;
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0.0f, 0.0f, -800.0f);

    glRotatef(-90, 1, 0, 0);
    glRotatef(-90, 0, 0, 1);

    glTranslatef(trans, 0, 0);

    // Lighting
    POINT3F lightPos0(0, 0, 180);
    phSetLight(0, lightPos0, 1, 1);

    POINT3F lightPos1(140, 100, 160);
    phSetLight(7, lightPos1, 5, 9);

    // Alpha blending
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);

    glDisable(GL_CULL_FACE);

    glPushMatrix();

    glRotatef(rquad1, 0.0, 1.0, 0.0);
    glRotatef(rquad3, 0.0, 0.0, 1.0);

    // ---- Visualization Mode 1: Rectangular Cartesian Grid ----
    if (cartoon == 1) {
        POINT3F S1((float)Xx, (float)Yy, (float)Zz);
        phTranslatef(S1);

        POINT3F o1(0, 0, 0), x1(1, 0, 0), y1(0, 1, 0);
        phSetColor(0, 0, 225);

        glPushMatrix();
        if (move_mode == 0) {
            glRotatef(8 * t_anim, 0, 0, 1);
        }

        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        phCoordinate(o1, x1, y1, 70);

        RGBcolor color(12, 170, 12);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        phSurface(&cached_rect[0][0], 69, 69, color);
        glPopMatrix();
    }

    // ---- Visualization Mode 0: Circular/Polar Grid ----
    if (cartoon == 0) {
        POINT3F S2((float)Xx, (float)Yy, (float)Zz);
        phTranslatef(S2);

        POINT3F o2(0, 0, 0), x2(1, 0, 0), y2(0, 1, 0);
        phSetColor(0, 0, 225);

        glPushMatrix();
        if (move_mode == 0) {
            glRotatef(4 * t_anim, 0, 0, 1);
        }

        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        phCoordinate(o2, x2, y2, 80);

        RGBcolor color(12, 170, 12);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        phSurface(&cached_polar[0][0], 43, 43, color);
        glPopMatrix();
    }

    glPopMatrix();
}

// ==========================================================================
// main()
// ==========================================================================

int main(int /*argc*/, char* /*argv*/[])
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        fprintf(stderr, "SDL_Init error: %s\n", SDL_GetError());
        return 1;
    }

    // Request OpenGL 2.1 compatibility profile (legacy GL)
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    int win_w = 1280, win_h = 800;
    SDL_Window *window = SDL_CreateWindow(
        "3D Magnetic Field Visualization",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        win_w, win_h,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
    );
    if (!window) {
        fprintf(stderr, "SDL_CreateWindow error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_GLContext gl_context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, gl_context);
    SDL_GL_SetSwapInterval(1); // vsync

    // Init OpenGL state
    gl_init();
    gl_resize(win_w, win_h);

    // Init Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();
    // Make the UI more compact
    ImGuiStyle &style = ImGui::GetStyle();
    style.WindowRounding = 4.0f;
    style.FrameRounding = 2.0f;
    style.ItemSpacing = ImVec2(6, 4);
    style.FramePadding = ImVec2(6, 3);

    ImGui_ImplSDL2_InitForOpenGL(window, gl_context);
    ImGui_ImplOpenGL2_Init();

    // Mouse drag state
    bool mouse_dragging = false;
    int drag_start_x = 0, drag_start_y = 0;

    bool running = true;
    Uint32 last_tick = SDL_GetTicks();

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);

            if (event.type == SDL_QUIT) {
                running = false;
            }

            if (event.type == SDL_WINDOWEVENT &&
                event.window.event == SDL_WINDOWEVENT_RESIZED) {
                win_w = event.window.data1;
                win_h = event.window.data2;
                gl_resize(win_w, win_h);
            }

            // Mouse rotation — only when ImGui doesn't want the mouse
            if (!io.WantCaptureMouse) {
                if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                    mouse_dragging = true;
                    drag_start_x = event.button.x;
                    drag_start_y = event.button.y;
                }
                if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT) {
                    mouse_dragging = false;
                }
                if (event.type == SDL_MOUSEMOTION && mouse_dragging) {
                    int dx = event.motion.x - drag_start_x;
                    int dy = event.motion.y - drag_start_y;
                    rquad1 -= 0.25f * dy;
                    rquad3 -= 0.25f * dx;
                    drag_start_x = event.motion.x;
                    drag_start_y = event.motion.y;
                }
                // Scroll wheel for zoom
                if (event.type == SDL_MOUSEWHEEL) {
                    trans += event.wheel.y * 15.0f;
                }
            }

            // Keyboard shortcuts
            if (event.type == SDL_KEYDOWN && !io.WantCaptureKeyboard) {
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE: running = false; break;
                    case SDLK_r: // reset view
                        Zz = -20; Xx = 0; Yy = 0;
                        rquad1 = -20; rquad3 = 0;
                        trans = 130;
                        break;
                    case SDLK_1: cartoon = 1; break;
                    case SDLK_2: cartoon = 0; break;
                    case SDLK_SPACE:
                        move_mode = (move_mode == 0) ? 1 : 0;
                        break;
                }
            }
        }

        // Animation timer
        Uint32 now = SDL_GetTicks();
        float dt = (now - last_tick) / 1000.0f;
        last_tick = now;
        if (move_mode == 0) {
            t_anim += dt * 30.0f; // roughly match original timer speed
        }

        // --- ImGui frame ---
        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        // Control panel
        ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(300, 0), ImGuiCond_FirstUseEver);
        ImGui::Begin("Controls");

        ImGui::SeparatorText("Visualization Mode");
        if (ImGui::RadioButton("Rectangular Grid", cartoon == 1)) cartoon = 1;
        ImGui::SameLine();
        if (ImGui::RadioButton("Circular Grid", cartoon == 0)) cartoon = 0;

        ImGui::SeparatorText("Animation");
        if (ImGui::RadioButton("Static", move_mode == 1)) move_mode = 1;
        ImGui::SameLine();
        if (ImGui::RadioButton("Auto-Rotate", move_mode == 0)) move_mode = 0;

        ImGui::SeparatorText("Parameters");
        ImGui::SliderFloat("R (radius)", &R_param, 1.0f, 50.0f, "%.1f");
        ImGui::SliderFloat("A (scale)", &A_param, 1.0f, 30.0f, "%.1f");

        // Current slider — display the computed value like original
        ImGui::SliderFloat("I (current)", &I_param, 10000.0f, 500000.0f, "%.0f");
        float display_I = (10 * I_param) * 0.0000012f;
        ImGui::Text("  Effective I: %.4f", display_I);

        ImGui::SeparatorText("Position");
        ImGui::DragInt("X", &Xx, 1.0f);
        ImGui::DragInt("Y", &Yy, 1.0f);
        ImGui::DragInt("Z", &Zz, 1.0f);

        if (ImGui::Button("Reset Position")) {
            Zz = -20; Xx = 0; Yy = 0;
            rquad1 = -20; rquad3 = 0;
            trans = 130;
        }

        ImGui::SeparatorText("Zoom");
        ImGui::SliderFloat("Distance", &trans, -200.0f, 500.0f, "%.0f");

        ImGui::Separator();
        ImGui::TextWrapped("Drag mouse to rotate. Scroll to zoom. Press R to reset, 1/2 to switch modes, Space to toggle rotation.");

        ImGui::End();

        // About window (toggled)
        static bool show_about = false;
        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("Help")) {
                ImGui::MenuItem("About", nullptr, &show_about);
                if (ImGui::MenuItem("Quit", "Esc")) running = false;
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        if (show_about) {
            ImGui::SetNextWindowSize(ImVec2(400, 200), ImGuiCond_FirstUseEver);
            if (ImGui::Begin("About", &show_about)) {
                ImGui::TextWrapped(
                    "3D Magnetic Field Visualization\n\n"
                    "Original: Ph3DSys by Mars (September 2003)\n"
                    "Built with Borland C++ Builder 6, OpenGL, VCL\n\n"
                    "Linux port: SDL2 + OpenGL + Dear ImGui\n\n"
                    "Simulates the magnetic field distribution around\n"
                    "a rectangular current-carrying loop using the\n"
                    "Biot-Savart law."
                );
            }
            ImGui::End();
        }

        // --- Render ---
        ImGui::Render();

        // Render 3D scene
        render_scene();

        // Render ImGui on top
        ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());

        SDL_GL_SwapWindow(window);
    }

    // Cleanup
    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    SDL_GL_DeleteContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
