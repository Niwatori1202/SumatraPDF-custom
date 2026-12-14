/* Copyright 2022 the SumatraPDF project authors (see AUTHORS file).
   License: GPLv3 */

void UpdateDeltaPerLine();

LRESULT CALLBACK WndProcCanvas(HWND, UINT, WPARAM, LPARAM);
LRESULT WndProcCanvasAbout(MainWindow*, HWND, UINT, WPARAM, LPARAM);
bool IsDragDistance(int x1, int x2, int y1, int y2);
void CancelDrag(MainWindow*);

extern Kind kNotifAnnotation;

// Timer for mouse wheel smooth scrolling (no longer used, kept for compatibility)
constexpr UINT_PTR kSmoothScrollTimerID = 6;

// stops vsync-paced smooth scroll animation for this window (if running)
void StopSmoothScroll(MainWindow*);

// hides the link target preview popup (if shown for this window)
void HideLinkPreview(MainWindow*);
