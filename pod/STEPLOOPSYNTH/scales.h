#ifndef SCALES_H
#define SCALES_H

// MIDI root note for quantization
extern int root_note;

// Scale selector (0: Chromatic, 1: Major, 2: Minor)
extern int scale_type;

// Lookup tables for scales (12 slots max per scale)
extern const int scales[3][12];

// Change scale (wraps 0–2)
void ChangeScale(int inc);

// Convert knob value to quantized MIDI note in given scale/octave
int GetQuantizedNote(float knob_val, int octave);

// Get scale name for display
const char* GetScaleName(int scale_index);

// Snap frequency to nearest note in current scale
float SnapToScale(float frequency);

// Get number of available notes in current scale
int GetScaleNoteCount();

// Get note frequency at index in current scale
float GetScaleNoteAtIndex(int index);

#endif // SCALES_H
