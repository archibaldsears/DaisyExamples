// Step-Loop Synth Display Header - Refactored for better maintainability
#ifndef SYNTH_DISPLAY_H
#define SYNTH_DISPLAY_H

#include "daisy_seed.h"
#include "dev/oled_ssd130x.h"

using namespace daisy;

class SynthDisplay
{
  public:
    SynthDisplay() {}
    void Init();
    void Draw(int mode, int waveform, float tempo,
              int edit_step, int scale_type,
              float current_note = 60.0f, bool step_active = false,
              bool step_accent = false,
              int current_step_pos = 0, bool* step_active_array = nullptr,
              int vis_step = -1);

  private:
    OledDisplay<SSD130xI2c128x64Driver> display_;
    
    void DrawTempoInfo(int waveform, float tempo, int scale_type);
    void DrawPlayInfo(int step, float note, bool active, int waveform, int scale_type, float tempo);
    void DrawEditInfo(int step, float note, bool active, bool accent);

    void DrawStepVisualization(bool* steps, int current);
    const char* GetNoteName(float midi_note);
    
    // Helper functions for step visualization
    void FillSquare(int x, int y, int s);
    void OutlineSquare(int x, int y, int s);
    
    // Helper function for mode headers
    void DrawModeHeader(int mode);
};

#endif // SYNTH_DISPLAY_H