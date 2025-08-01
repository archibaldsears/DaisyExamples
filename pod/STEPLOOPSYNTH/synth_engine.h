#pragma once

#include "daisysp.h"
#include "daisy_pod.h"

using namespace daisysp;
using namespace daisy;

class SynthEngine {
public:
    // Audio components (following Daisy conventions)
    Oscillator osc;
    AdEnv env;
    Svf filter;
    Metro tick;
    
    // Parameters (like SynthVoice.cpp)
    float tempo;
    float filter_freq;
    float env_out;
    int waveform;
    
    // Note frequencies array
    static const int NUM_NOTES = 49;
    static float note_frequencies[NUM_NOTES];
    
    // Constructor
    SynthEngine();
    
    // Initialization (simple like SynthVoice)
    void Init(float sample_rate);
    
    // Audio processing (following Daisy pattern)
    void NextSamples(float &sig);
    
    // Simple parameter setters
    void SetTempo(float new_tempo);
    void SetFilterFreq(float freq);
    void SetWaveform(int wave);
    void TriggerNote(float frequency, float decay_time, bool accent);
    
    // Note utilities
    static float NoteToFrequency(const char* note_name);
    static float GetNoteFrequency(int index);
}; 