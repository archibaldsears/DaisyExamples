#include "daisy_pod.h"
#include "daisysp.h"
#include "scales.h"
#include "display.h"
#include "synth_engine.h"
#include <cmath>
#include <cstring>

using namespace daisy;
using namespace daisysp;

DaisyPod hw;

// Synth engine
SynthEngine synth;

// Sequencer state
int mode = 2;  // Start in Edit mode (0: Play, 1: Tempo, 2: Edit)
int edit_step = 0;
volatile int playhead_step = 0;
int waveform = 2;  // Triangle wave
bool pattern_playing = false;  // Start/stop pattern

// Step data (16 steps)
float step_pitches[16];
bool step_active[16];
float step_decay[16];
bool step_accent[16];  // Accent for each step

// Global parameters (now handled by SynthEngine)

// Control tracking
float old_k1 = 0.0f, old_k2 = 0.0f;
float k1 = 0.0f, k2 = 0.0f;

// Note frequencies in ascending order (C1 to C5)
// This ensures knob 1 goes from lowest to highest frequency
float note_frequencies[] = {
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
const int NUM_NOTES = sizeof(note_frequencies) / sizeof(note_frequencies[0]);

// Helper function to convert note name to frequency
float NoteToFrequency(const char* note_name) {
    // Reference: A4 = 440.0 Hz
    const float A4_FREQ = 440.0f;
    
    // Note names: C, C#, D, D#, E, F, F#, G, G#, A, A#, B
    const char* note_names[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    
    // Semitone distances from A (A = 0, A# = 1, B = 2, C = 3, etc.)
    const int semitone_distances[] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 1, 2};
    
    // Parse note name (e.g., "C#3" -> note="C#", octave=3)
    char note[4] = {0};
    int octave = 4; // Default to middle C octave
    
    int len = strlen(note_name);
    if (len >= 2) {
        if (note_name[1] == '#') {
            // Sharp note (e.g., "C#3")
            note[0] = note_name[0];
            note[1] = '#';
            if (len >= 3) {
                // Handle multi-digit octaves (e.g., "C#10")
                if (len >= 4 && note_name[3] >= '0' && note_name[3] <= '9') {
                    octave = (note_name[2] - '0') * 10 + (note_name[3] - '0');
                } else {
                    octave = note_name[2] - '0';
                }
            }
        } else {
            // Natural note (e.g., "C3")
            note[0] = note_name[0];
            if (len >= 2) {
                // Handle multi-digit octaves (e.g., "C10")
                if (len >= 3 && note_name[2] >= '0' && note_name[2] <= '9') {
                    if (len >= 4 && note_name[3] >= '0' && note_name[3] <= '9') {
                        octave = (note_name[2] - '0') * 10 + (note_name[3] - '0');
                    } else {
                        octave = note_name[2] - '0';
                    }
                }
            }
        }
    }
    
    // Find the note index
    for (int i = 0; i < 12; i++) {
        if (strcmp(note, note_names[i]) == 0) {
            // Calculate total semitones from A4
            int octave_diff = octave - 4;  // Octave difference from A4
            int total_semitones = octave_diff * 12 + semitone_distances[i];
            
            // Calculate frequency: A4 * 2^(semitones/12)
            return A4_FREQ * powf(2.0f, total_semitones / 12.0f);
        }
    }
    
    return A4_FREQ; // Default to A4 if note not found
}

// Note frequencies are now defined directly above

// Display
SynthDisplay display;

// Function declarations
void UpdateControls();  // Handle all user input (buttons, knobs, encoder)
void UpdateLeds();      // Update LED colors based on current state

/**
 * Audio callback function - called by the audio system for each audio block
 * @param in Input audio buffer (unused in this synth)
 * @param out Output audio buffer (stereo)
 * @param size Number of samples to process
 */
static void AudioCallback(AudioHandle::InterleavingInputBuffer in,
                          AudioHandle::InterleavingOutputBuffer out,
                          size_t size)
{
    UpdateControls();  // Process user input

    float sig = 0.0f;  // Audio signal
    
    // Process audio samples (stereo, so increment by 2)
    for(size_t i = 0; i < size; i += 2)
    {
        // Generate audio using SynthEngine
        synth.NextSamples(sig);
        
        // Handle step triggering in Play mode (only when pattern is playing)
        if(synth.tick.Process() && mode == 0 && pattern_playing)
        {
            // Remember current step for display visualization
            playhead_step = edit_step;
            
            // Check current step first, then increment
            if(step_active[edit_step])
            {
                synth.TriggerNote(step_pitches[edit_step], step_decay[edit_step], step_accent[edit_step]);
            }
            
            // Increment step after processing
            edit_step = (edit_step + 1) % 16;  // Wrap around 0-15
        }
        
        // Output stereo audio (same signal to both channels)
        out[i] = sig;     // Left channel
        out[i + 1] = sig; // Right channel
    }
}

/**
 * Main function - initializes hardware and runs the main loop
 * @return Never returns (infinite loop)
 */
int main(void)
{
    float sample_rate;  // Audio sample rate (typically 48000 Hz)
    
    // Initialize DaisyPod hardware
    hw.Init();                    // Initialize all hardware components
    hw.SetAudioBlockSize(4);      // Set audio block size for low latency
    sample_rate = hw.AudioSampleRate();  // Get current sample rate
    
    // Initialize SynthEngine
    synth.Init(sample_rate);
    
    // Note frequencies are already initialized in the array above
    // No need to convert from note names anymore
    
    // Initialize sequencer state for all 16 steps
    for(int i = 0; i < 16; i++)
    {
        step_pitches[i] = 110.0f;  // Default pitch (A2)
        step_active[i] = false;    // All steps initially inactive
        step_decay[i] = 0.5f;      // Default decay time
        step_accent[i] = false;    // No accents initially
    }
    
    // Initialize control state
    old_k1 = old_k2 = 0.0f;  // Initialize knob tracking variables
    
    // Initialize display
    display.Init();           // Initialize OLED display
    
    // Start hardware subsystems
    hw.StartAdc();           // Start analog-to-digital conversion
    hw.StartAudio(AudioCallback);  // Start audio processing
    
    // Main application loop
    while(1)
    {
        // Determine which step to show for display
        int display_step = edit_step;  // Default to edit_step
        if (mode == 0 && pattern_playing) {
            display_step = playhead_step;  // Use playhead_step when playing
        }
        
        // Get current step info for display
        bool current_step_active = step_active[display_step];  // Is current step active?
        float current_note = 60.0f;                        // Default MIDI note (middle C)
        
        // Convert frequency to MIDI note for display
        if (step_pitches[display_step] > 0) {
            current_note = 69.0f + 12.0f * log2f(step_pitches[display_step] / 440.0f);  // Convert Hz to MIDI note
        }
        
        // Update display with current state
        display.Draw(mode, synth.waveform, synth.tempo, display_step, scale_type, 
                    current_note, current_step_active, step_accent[display_step], edit_step, step_active, playhead_step);
        
        // Update LED indicators
        UpdateLeds();
        
        System::Delay(16);  // ~60 FPS update rate
    }
}

/**
 * UpdateControls - Handle all user input and update system state
 * Processes buttons, knobs, and encoder input based on current mode
 */
void UpdateControls()
{
    // Process all hardware inputs (knobs, buttons, encoder)
    hw.ProcessAnalogControls();  // Update knob values
    hw.ProcessDigitalControls(); // Update button and encoder states
    
    // Get current knob values (0.0 to 1.0)
    k1 = hw.knob1.Process();  // Knob 1 value
    k2 = hw.knob2.Process();  // Knob 2 value
    
    // Get encoder state
    int enc = hw.encoder.Increment();        // Encoder rotation (-1, 0, +1)
    bool enc_click = hw.encoder.RisingEdge(); // Encoder button press
    
    // Track Button 1 hold state for combination shortcuts
    static bool button1_held = false;
    if (hw.button1.Pressed()) button1_held = true;      // Button 1 is being held
    if (hw.button1.FallingEdge()) button1_held = false; // Button 1 was released
    
    // Global mode transitions using encoder click
    if (enc_click) {
        if (mode == 0) {      // Play mode -> Edit mode
            mode = 2;
        } else if (mode == 1) { // Tempo mode -> Play mode
            mode = 0;
        } else if (mode == 2) { // Edit mode -> Play mode
            mode = 0;
        }
    }
    
    // Global: Hold Button 1 + Press Button 2 -> Tempo Mode (only from Play mode)
    if (button1_held && hw.button2.RisingEdge()) {
        if (mode == 0) {      // Play mode -> Tempo mode
            mode = 1;
        }
        // Note: This combination does NOT work from Edit mode
    }
    
    // Handle mode-specific controls
    switch (mode)
    {
        case 0: // PLAY mode - Pattern playback and global controls
        {
            // Main Encoder: Navigate between steps (1-16)
            if (enc != 0) {
                edit_step += enc;                                    // Add encoder change
                edit_step = (edit_step % 16 + 16) % 16;            // Wrap around 0-15
            }
            
            // Button 2: Start/Stop pattern playback
            if (hw.button2.RisingEdge()) {
                pattern_playing = !pattern_playing;  // Toggle play state
                if (!pattern_playing) {
                    edit_step = 0;  // Reset to step 1 when stopping
                }
            }
            
            // Knob 1: Adjust tempo (60-240 BPM)
            if(abs(old_k1 - k1) > 0.00005f)  // Check if knob moved significantly
            {
                synth.SetTempo(60.0f + k1 * 180.0f);  // Map 0.0-1.0 to 60-240 BPM
            }
            
            // Knob 2: Filter cutoff frequency (100-20000 Hz)
            if(abs(old_k2 - k2) > 0.00005f)  // Check if knob moved significantly
            {
                synth.SetFilterFreq(100.0f + k2 * 19900.0f);  // Map 0.0-1.0 to 100-20000 Hz
            }
            
            break;
        }

        case 1: // TEMPO mode - Fine tempo adjustment and scale selection
        {
            // Main Encoder: Coarse tempo adjustment (±5 BPM per click)
            if (enc != 0) {
                float new_tempo = synth.tempo + enc * 5.0f;  // Add encoder change
                if (new_tempo < 60.0f) new_tempo = 60.0f;   // Clamp minimum
                if (new_tempo > 240.0f) new_tempo = 240.0f; // Clamp maximum
                synth.SetTempo(new_tempo);                  // Update sequencer timing
            }
            
            // Knob 1: Fine tempo adjustment (±50 BPM range)
            if(abs(old_k1 - k1) > 0.00005f)  // Check if knob moved significantly
            {
                float new_tempo = synth.tempo + (k1 - old_k1) * 50.0f;  // Add fine adjustment
                if (new_tempo < 60.0f) new_tempo = 60.0f;              // Clamp minimum
                if (new_tempo > 240.0f) new_tempo = 240.0f;            // Clamp maximum
                synth.SetTempo(new_tempo);                              // Update sequencer timing
            }
            
            // Knob 2: Scale selection (0=Chromatic, 1=Major, 2=Minor)
            if(abs(old_k2 - k2) > 0.00005f)  // Check if knob moved significantly
            {
                int new_scale_type = static_cast<int>(k2 * 2.99f);  // Map 0.0-1.0 to 0-2
                new_scale_type = (new_scale_type % 3 + 3) % 3;      // Safe wrap-around for negatives
                
                // If scale changed, snap all existing notes to the new scale
                if (new_scale_type != scale_type) {
                    scale_type = new_scale_type;
                    for (int i = 0; i < 16; i++) {
                        if (step_pitches[i] > 0) {
                            step_pitches[i] = SnapToScale(step_pitches[i]);
                        }
                    }
                }
            }
            
            // Button 1: Return to Play Mode
            if (hw.button1.RisingEdge() && !button1_held) {
                mode = 0;  // Exit to Play mode
            }
            
            break;
        }

        case 2: // EDIT mode - Step editing and note programming
        {
            // Main Encoder: Navigate between steps (1-16)
            if (enc != 0) {
                edit_step += enc;                                    // Add encoder change
                edit_step = (edit_step % 16 + 16) % 16;            // Wrap around 0-15
            }
            
            // Button 2: Toggle step on/off (only when not held for fine-tuning)
            if (hw.button2.RisingEdge() && !hw.button2.Pressed()) {
                step_active[edit_step] = !step_active[edit_step];  // Toggle step activation
            }
            
            // Button 1: Toggle accent for current step
            if (hw.button1.RisingEdge() && !button1_held) {
                step_accent[edit_step] = !step_accent[edit_step];  // Toggle accent state
            }
            
            // Knob 1: Set pitch for current step
            if(abs(old_k1 - k1) > 0.00005f)  // Check if knob moved significantly
            {
                // Select from available notes in current scale
                int scale_note_count = GetScaleNoteCount();
                int pitch_index = static_cast<int>(k1 * (scale_note_count - 1));  // Map 0.0-1.0 to 0 to scale_note_count-1
                pitch_index = (pitch_index % scale_note_count + scale_note_count) % scale_note_count;  // Safe wrap-around
                step_pitches[edit_step] = GetScaleNoteAtIndex(pitch_index);  // Set note frequency from scale
            }
            
            // Knob 2: Set decay time for current step (0.0-1.0)
            if(abs(old_k2 - k2) > 0.00005f)  // Check if knob moved significantly
            {
                step_decay[edit_step] = k2;  // Set decay time (0.0 = short, 1.0 = long)
            }
            
            break;
        }
    }
    
    // Store current knob values for next comparison
    old_k1 = k1;  // Store Knob 1 value for change detection
    old_k2 = k2;  // Store Knob 2 value for change detection
}

/**
 * UpdateLeds - Update LED colors based on current system state
 * LED1 shows current mode, LED2 shows step activation status
 */
void UpdateLeds()
{
    // LED1: Mode indicator
    if (mode == 0) {
        if (pattern_playing) {
            hw.led1.Set(0.0f, 1.0f, 0.0f);  // Bright green = Play mode (playing)
        } else {
            hw.led1.Set(0.0f, 0.5f, 0.0f);  // Dim green = Play mode (stopped)
        }
    } else if (mode == 1) {
        hw.led1.Set(1.0f, 1.0f, 0.0f);  // Yellow = Tempo mode  
    } else {
        hw.led1.Set(0.0f, 0.0f, 1.0f);  // Blue = Edit mode
    }
    
    // LED2: Step activation indicator - use correct step based on mode
    int led_step = edit_step;  // Default to edit_step
    if (mode == 0 && pattern_playing) {
        led_step = playhead_step;  // Use playhead_step when playing
    }
    
    if (step_active[led_step]) {
        hw.led2.Set(1.0f, 0.0f, 0.0f);  // Red = current step is active
    } else {
        hw.led2.Set(0.0f, 0.0f, 0.0f);  // Off = current step is inactive
    }
    hw.UpdateLeds();  // Apply LED changes to hardware
}
 