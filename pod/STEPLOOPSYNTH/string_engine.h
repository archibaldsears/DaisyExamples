#pragma once

#include "daisysp.h"
#include "daisy_pod.h"


using namespace daisysp;
using namespace daisy;

class StringEngine {
public:
    StringVoice string_voice;
    Metro tick;
    
    float tempo;
    float freq;
    float accent;
    float structure;
    float brightness;
    float damping;
    
    StringEngine();
    void Init(float sample_rate);
    float Process(bool trigger = false);
    void SetTempo(float new_tempo);
    void SetFreq(float new_freq);
    void SetAccent(float new_accent);
    void SetStructure(float new_structure);
    void SetBrightness(float new_brightness);
    void SetDamping(float new_damping);
}; 