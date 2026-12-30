#pragma once

/// Cross-module gameplay statistics shared between PlayLayer hooks and HUD labels.
struct RuntimeStats {
    inline static int wouldDeaths = 0;
    inline static int objectsPassed = 0;
    inline static double bestRun = 0.0;
    inline static double runStart = 0.0;
    inline static int runDeaths = 0;
    inline static float sessionTime = 0.f;
    inline static float runTime = 0.f;
    inline static float accuracy = 100.f;
    inline static int cheatsActive = 0;
    inline static float autoClickTimer = 0.f;
    inline static bool autoClickHeld = false;
    inline static int lastPercent = 0;
};
