#include "string_engine.h"


using namespace daisysp;
using namespace daisy;

StringEngine::StringEngine() 
    : tempo(120.0f)
    , freq(440.0f)
    , accent(0.5f)
    , structure(0.5f)
    , brightness(0.5f)
    , damping(0.5f)
{
}

void StringEngine::Init(float sample_rate) {
    string_voice.Init(sample_rate);
    tick.Init(tempo / 60.0f, sample_rate);
    
    string_voice.SetFreq(freq);
    string_voice.SetAccent(accent);
    string_voice.SetStructure(structure);
    string_voice.SetBrightness(brightness);
    string_voice.SetDamping(damping);
    string_voice.SetSustain(false);
}

float StringEngine::Process(bool trigger) {
    return string_voice.Process(trigger);
}

void StringEngine::SetTempo(float new_tempo) {
    tempo = new_tempo;
    tick.SetFreq(tempo / 60.0f);
}

void StringEngine::SetFreq(float new_freq) {
    freq = new_freq;
    string_voice.SetFreq(freq);
}

void StringEngine::SetAccent(float new_accent) {
    accent = new_accent;
    string_voice.SetAccent(accent);
}

void StringEngine::SetStructure(float new_structure) {
    structure = new_structure;
    string_voice.SetStructure(structure);
}

void StringEngine::SetBrightness(float new_brightness) {
    brightness = new_brightness;
    string_voice.SetBrightness(brightness);
}

void StringEngine::SetDamping(float new_damping) {
    damping = new_damping;
    string_voice.SetDamping(damping);
} 