#include "synth_engine.h"

// Note frequencies array
float SynthEngine::note_frequencies[NUM_NOTES] = {
    // Octave 1 (C1-B1)
    32.70f, 34.65f, 36.71f, 38.89f, 41.20f, 43.65f, 46.25f, 49.00f, 51.91f, 55.00f, 58.27f, 61.74f,
    // Octave 2 (C2-B2)
    65.41f, 69.30f, 73.42f, 77.78f, 82.41f, 87.31f, 92.50f, 98.00f, 103.83f, 110.00f, 116.54f, 123.47f,
    // Octave 3 (C3-B3)
    130.81f, 138.59f, 146.83f, 155.56f, 164.81f, 174.61f, 185.00f, 196.00f, 207.65f, 220.00f, 233.08f, 246.94f,
    // Octave 4 (C4-B4)
    261.63f, 277.18f, 293.66f, 311.13f, 329.63f, 349.23f, 369.99f, 392.00f, 415.30f, 440.00f, 466.16f, 493.88f,
    // Octave 5 (C5)
    523.25f
};

SynthEngine::SynthEngine() 
    : tempo(120.0f)
    , filter_freq(20000.0f)
    , env_out(0.0f)
    , waveform(2)
{
}

void SynthEngine::Init(float sample_rate) {
    osc.Init(sample_rate);
    env.Init(sample_rate);
    filter.Init(sample_rate);
    tick.Init(tempo / 60.0f, sample_rate);
    
    osc.SetWaveform(Oscillator::WAVE_TRI);
    osc.SetFreq(440.0f);
    osc.SetAmp(0.25f);
    
    env.SetTime(ADENV_SEG_ATTACK, 0.01f);
    env.SetTime(ADENV_SEG_DECAY, 0.5f);
    env.SetMax(1.0f);
    env.SetMin(0.0f);
    
    filter.SetFreq(filter_freq);
    filter.SetRes(0.7f);
}

void SynthEngine::NextSamples(float &sig) {
    env_out = env.Process();
    sig = osc.Process();
    filter.Process(sig);
    sig = filter.Low();
    sig *= env_out;
}

void SynthEngine::SetTempo(float new_tempo) {
    tempo = new_tempo;
    tick.SetFreq(tempo / 60.0f);
}

void SynthEngine::SetFilterFreq(float freq) {
    filter_freq = freq;
    filter.SetFreq(filter_freq);
}

void SynthEngine::SetWaveform(int wave) {
    waveform = wave;
    osc.SetWaveform(wave);
}

void SynthEngine::TriggerNote(float frequency, float decay_time, bool accent) {
    env.Trigger();
    osc.SetFreq(frequency);
    env.SetTime(ADENV_SEG_DECAY, decay_time);
    osc.SetAmp(accent ? 0.5f : 0.25f);
}

float SynthEngine::NoteToFrequency(const char* note_name) {
    // Simple note to frequency conversion
    if (strcmp(note_name, "A4") == 0) return 440.0f;
    if (strcmp(note_name, "C4") == 0) return 261.63f;
    if (strcmp(note_name, "G4") == 0) return 392.0f;
    return 440.0f; // Default to A4
}

float SynthEngine::GetNoteFrequency(int index) {
    if (index >= 0 && index < NUM_NOTES) {
        return note_frequencies[index];
    }
    return 440.0f;
} 