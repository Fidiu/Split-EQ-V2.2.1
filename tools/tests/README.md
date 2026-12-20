# Smart Analyze V2.2.0 - offline tests (no JUCE needed)

Build from the project root with g++ 9+ / clang (C++17):

    g++ -std=c++17 -O2 -ISource tools/tests/planner_acceptance.cpp -o planner_acceptance && ./planner_acceptance
    g++ -std=c++17 -O2 -ISource tools/tests/engine_capture_sim.cpp -o engine_capture_sim && ./engine_capture_sim 1     # mode 0 / 1 / 2
    g++ -std=c++17 -O2 -ISource -Itools/tests tools/tests/classifier_calibration.cpp -o calib && ./calib

- planner_acceptance: synthetic spectra with known problems (resonance 310 Hz, mud, rumble, harsh, sibilance, wide bass); checks frequencies found, deviation drop, clean sound = no corrections, unclear source never boosts, limited master gentle caps.
- engine_capture_sim: feeds audio + spectrum frames through the real engine; prints when each listening mode stops and what it finds. The signals are synthetic (pink noise, tones): it tests the mechanics, not musical taste.
- classifier_calibration: noise-perturbed prototype features; prints family-level accuracy vs confidence (used to choose the softmax sharpness and the 60 % "unclear" threshold).
