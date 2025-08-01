#include "display.h"
#include "scales.h"
#include <cmath>

using namespace daisy;

//-------------------------------------------------------------------------------
// Helper functions
//-------------------------------------------------------------------------------
static const char* MODE_NAMES[] = {"PLAY", "TEMPO", "EDIT"};

inline void WriteLine(OledDisplay<SSD130xI2c128x64Driver>& disp, int line, const char* text)
{
    disp.SetCursor(0, line * 8);
    disp.WriteString(text, Font_6x8, true);
}

//-------------------------------------------------------------------------------
// SynthDisplay methods
//-------------------------------------------------------------------------------
void SynthDisplay::Init()
{
    OledDisplay<SSD130xI2c128x64Driver>::Config cfg;
    display_.Init(cfg);
    display_.Fill(false);
    display_.Update();
}

void SynthDisplay::DrawModeHeader(int mode)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "MODE: %s", MODE_NAMES[mode]);
    WriteLine(display_, 0, buf);
}

void SynthDisplay::Draw(int mode, int waveform, float tempo,
                        int edit_step, int scale_type,
                        float current_note, bool step_active,
                        bool step_accent,
                        int current_step_pos, bool* step_active_array,
                        int vis_step)
{
    display_.Fill(false);
    if(mode == 2)
        DrawEditInfo(edit_step, current_note, step_active, step_accent);
    else if(mode == 0)
        DrawPlayInfo(current_step_pos, current_note, step_active, waveform, scale_type, tempo);
    else
        DrawTempoInfo(waveform, tempo, scale_type);

    if(step_active_array)
        DrawStepVisualization(step_active_array,
                              (vis_step >= 0) ? vis_step : current_step_pos);

    display_.Update();
}

//-------------------------------------------------------------------------------
// Display modes
//-------------------------------------------------------------------------------
void SynthDisplay::DrawTempoInfo(int waveform, float tempo, int scale_type)
{
    char buf[32];
    DrawModeHeader(1); // TEMPO mode
    
    if (tempo < 10.0f || tempo > 300.0f) {
        snprintf(buf, sizeof(buf), "BAD TEMPO: %.1f", tempo);
    } else {
        snprintf(buf, sizeof(buf), "TEMPO: %d BPM", static_cast<int>(tempo));
    }
    WriteLine(display_, 1, buf);
    snprintf(buf, sizeof(buf), "SCALE: %s", GetScaleName(scale_type));
    WriteLine(display_, 2, buf);
    
    static const char* tempo_instructions[] = {
        "ENC: Adjust Tempo",
        "K1: FineAdj K2:Scale",
        "B1:Back to Play"
    };
    
    for(int i = 0; i < 3; ++i)
        WriteLine(display_, 3 + i, tempo_instructions[i]);
}

void SynthDisplay::DrawEditInfo(int step, float note,
                                bool active, bool accent)
{
    char buf[32];
    DrawModeHeader(2); // EDIT mode
    
    snprintf(buf, sizeof(buf), "STEP: %02d %s %s",
             step + 1,
             active ? "ON" : "OFF",
             accent ? "ACC" : "");
    WriteLine(display_, 1, buf);
    snprintf(buf, sizeof(buf), "NOTE: %s", GetNoteName(note));
    WriteLine(display_, 2, buf);
    snprintf(buf, sizeof(buf), "FREQ: %.0fHz",
             440.0f * powf(2.0f, (note - 69.0f) / 12.0f));
    WriteLine(display_, 3, buf);
    
    static const char* edit_instructions[] = {
        "K1:Pitch  K2:Decay",
        "B1:Accent B2:Toggle"
    };
    
    for(int i = 0; i < 2; ++i)
        WriteLine(display_, 4 + i, edit_instructions[i]);
}

void SynthDisplay::DrawPlayInfo(int step, float note,
                                bool active, int waveform,
                                int scale_type, float tempo)
{
    char buf[32];
    DrawModeHeader(0); // PLAY mode
    
    snprintf(buf, sizeof(buf), "STEP: %02d %s", step + 1,
             active ? "ON" : "OFF");
    WriteLine(display_, 1, buf);
    snprintf(buf, sizeof(buf), "NOTE: %s", GetNoteName(note));
    WriteLine(display_, 2, buf);
    snprintf(buf, sizeof(buf), "TEMPO: %d BPM", static_cast<int>(tempo));
    WriteLine(display_, 3, buf);
    
    static const char* play_instructions[] = {
        "B2:Start/Stop",
        "K1:Tempo  K2:Filter"
    };
    
    for(int i = 0; i < 2; ++i)
        WriteLine(display_, 4 + i, play_instructions[i]);
}



//-------------------------------------------------------------------------------
// Step visualization
//-------------------------------------------------------------------------------
void SynthDisplay::DrawStepVisualization(bool* steps, int current)
{
    const int SIZE = 8;
    const int COUNT = 16;
    const int Y = 56;
    for(int i = 0; i < COUNT; i++) {
        int x = i * SIZE;
        if(steps[i])
            FillSquare(x, Y, SIZE);
        else
            OutlineSquare(x, Y, SIZE);
        if(i == current)
            display_.DrawPixel(x + 3, Y - 2, true);
    }
}

void SynthDisplay::FillSquare(int x, int y, int s)
{
    for(int px = 0; px < s; px++)
        for(int py = 0; py < s; py++)
            display_.DrawPixel(x + px, y + py, true);
}

void SynthDisplay::OutlineSquare(int x, int y, int s)
{
    for(int i = 0; i < s; i++) {
        display_.DrawPixel(x + i, y, true);
        display_.DrawPixel(x + i, y + s - 1, true);
        display_.DrawPixel(x, y + i, true);
        display_.DrawPixel(x + s - 1, y + i, true);
    }
}

//-------------------------------------------------------------------------------
// Note name helper
//-------------------------------------------------------------------------------
const char* SynthDisplay::GetNoteName(float midi_note)
{
    static const char* NAMES[] = {"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
    int num = static_cast<int>(midi_note);
    num = num < 0 ? 0 : (num > 127 ? 127 : num);
    int idx = num % 12;
    int octave = (num / 12) - 1;
    static char buf[16];
    snprintf(buf, sizeof(buf), "%s%d", NAMES[idx], octave);
    return buf;
}