#include "scales.h"
#include "daisysp.h" // for DSY_CLAMP

// Global state
int root_note   = 60; // Middle C (C4)
int scale_type  = 0;  // Chromatic by default

// Scale lookup tables (max 12 steps per scale)
const int scales[3][12] = {
    {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11},       // Chromatic
    {0, 2, 4, 5, 7, 9, 11, 12, 14, 16, 17, 19},   // Major
    {0, 2, 3, 5, 7, 8, 10, 12, 14, 15, 17, 19}    // Minor
};

void ChangeScale(int inc)
{
    scale_type += inc;
    scale_type = (scale_type % 3 + 3) % 3; // Safe wrap-around for negatives
}

int GetQuantizedNote(float knob_val, int octave)
{
    int index = static_cast<int>(knob_val * 11.99f); // 0–11 index
    if (index < 0) index = 0;
    if (index > 11) index = 11;  // Safety clamp
    return root_note + scales[scale_type][index % 12] + (octave * 12);
}

const char* GetScaleName(int scale_index)
{
    const char* scale_names[] = {"CHROM", "MAJOR", "MINOR"};
    if (scale_index >= 0 && scale_index < 3) {
        return scale_names[scale_index];
    }
    return "UNKNOWN";
}

// Convert frequency to nearest note in current scale
float SnapToScale(float frequency)
{
    if (scale_type == 0) return frequency; // Chromatic - no snapping needed
    
    // Convert frequency to MIDI note
    float midi_note = 69.0f + 12.0f * log2f(frequency / 440.0f);
    int note_num = static_cast<int>(roundf(midi_note));
    
    // Find the nearest note in the current scale
    float closest_distance = 999.0f;
    int closest_note = note_num;
    
    // Check notes in multiple octaves around the current note
    for (int octave = -2; octave <= 2; octave++) {
        for (int i = 0; i < 12; i++) {
            int scale_note = root_note + scales[scale_type][i] + (octave * 12);
            float distance = abs(scale_note - note_num);
            if (distance < closest_distance) {
                closest_distance = distance;
                closest_note = scale_note;
            }
        }
    }
    
    // Convert back to frequency
    return 440.0f * powf(2.0f, (closest_note - 69.0f) / 12.0f);
}

// Get available notes for current scale (for knob selection)
int GetScaleNoteCount()
{
    if (scale_type == 0) return 49; // Chromatic has all 49 notes (C1-C5)
    
    // Major/Minor - count scale notes in the full range (C1-C5)
    int total_scale_notes = 0;
    for (int octave = 1; octave <= 5; octave++) {
        for (int i = 0; i < 7; i++) {
            int note_num = root_note + scales[scale_type][i] + ((octave - 4) * 12);
            if (note_num >= 24 && note_num <= 72) { // C1 to C5 range
                total_scale_notes++;
            }
        }
    }
    return total_scale_notes;
}

// Get note from scale at index (for knob selection)
float GetScaleNoteAtIndex(int index)
{
    if (scale_type == 0) {
        // Chromatic - use all 49 notes from C1 to C5
        if (index >= 49) index = index % 49; // Wrap around
        // Calculate frequency for C1 + index semitones
        int note_num = 24 + index; // C1 = MIDI note 24
        return 440.0f * powf(2.0f, (note_num - 69.0f) / 12.0f);
    } else {
        // Major/Minor - filter the full range to only scale notes
        // Calculate how many scale notes are in the full range (C1-C5)
        int total_scale_notes = 0;
        for (int octave = 1; octave <= 5; octave++) {
            for (int i = 0; i < 7; i++) {
                int note_num = root_note + scales[scale_type][i] + ((octave - 4) * 12);
                if (note_num >= 24 && note_num <= 72) { // C1 to C5 range
                    total_scale_notes++;
                }
            }
        }
        
        // Wrap the index
        if (index >= total_scale_notes) index = index % total_scale_notes;
        
        // Find the nth scale note in the full range
        int count = 0;
        for (int octave = 1; octave <= 5; octave++) {
            for (int i = 0; i < 7; i++) {
                int note_num = root_note + scales[scale_type][i] + ((octave - 4) * 12);
                if (note_num >= 24 && note_num <= 72) { // C1 to C5 range
                    if (count == index) {
                        return 440.0f * powf(2.0f, (note_num - 69.0f) / 12.0f);
                    }
                    count++;
                }
            }
        }
        
        // Fallback to C4 if something goes wrong
        return 261.63f;
    }
}
