# Step-Loop Synth - User Interface Guide

## Hardware Layout
- **Main Encoder**: Large encoder with button click and tactile indents (primary navigation)
- **Button 1**: Left button (mode access and return)
- **Button 2**: Right button (actions: start/stop, toggle steps)
- **Knob 1**: Left knob (parameter control)
- **Knob 2**: Right knob (parameter control)
- **OLED Display**: Shows current mode, parameters, and step information

## Control Philosophy
**Simplified approach with clear mode transitions:**
- **Encoder Click**: Primary mode switching (Edit ↔ Play ↔ Synth Editor)
- **Button combinations**: Secondary functions (scale change, tempo mode)
- **Direct knob control**: Immediate parameter adjustment
- **Visual feedback**: LEDs show mode and step status

---

## Mode System

### ✏️ **EDIT MODE** (Default)
**Access**: Power on default mode
**Display**: Shows current step, pitch, note name, and frequency

#### Controls:
- **Main Encoder**: Navigate between steps (1-16)
- **Encoder Click**: Switch to Play Mode
- **Button 2**: Toggle current step on/off
- **Button 1**: Toggle accent for current step
- **Knob 1**: Set pitch of current step (scale-aware: Chromatic=12 notes, Major/Minor=7 notes)
- **Knob 2**: Set decay time of current step (0.0-1.0)

#### Special Functions:
- **Hold Button 1 + Press Button 2**: Enter Tempo Mode (from Play Mode)

#### LED Indication:
- **LED 1**: Blue (Edit mode)
- **LED 2**: Red if step is active, off if inactive

---

### 🎵 **PLAY MODE**
**Access**: Encoder Click from Edit Mode
**Display**: Shows current step, note, tempo, and playback status

#### Controls:
- **Main Encoder**: Navigate between steps (1-16)
- **Encoder Click**: Switch to Synth Editor Mode
- **Button 2**: Start/Stop pattern playback
- **Button 1**: Return to Edit Mode
- **Knob 1**: Adjust tempo (60-240 BPM)
- **Knob 2**: Filter cutoff frequency (100-20000 Hz)

#### Playback Behavior:
- **Start**: Pattern begins playing from current step
- **Stop**: Pattern stops and resets to step 1
- **Step Navigation**: Can navigate steps while playing or stopped

#### LED Indication:
- **LED 1**: Bright green (playing) or dim green (stopped)
- **LED 2**: Red if current step is active, off if inactive

---

### 🎛️ **SYNTH EDITOR MODE**
**Access**: Encoder Click from Play Mode
**Display**: Shows synthesis parameters with visual bars and values

#### Mode Navigation:
- **Encoder Click**: Cycle to Edit Mode
- **Button 2**: Next page within Synth Editor (cycles through 4 pages)

#### Page Structure (4 Pages):
Each page displays 3 parameters that can be edited with knobs and encoder:

**Page 1: Filter**
- **Knob 1**: Filter Cutoff Frequency (100Hz - 20kHz)
- **Knob 2**: Filter Resonance (0.0 - 1.0) 
- **Encoder**: Filter Envelope Amount (0.0 - 1.0)

**Page 2: Oscillator**
- **Knob 1**: Base Pitch (50Hz - 5000Hz)
- **Knob 2**: Waveform Selection (Sine, Saw, Triangle, Square)
- **Encoder**: Pitch Bend Range (0-12 semitones)

**Page 3: Envelope**
- **Knob 1**: Attack Time (0.001s - 1.0s)
- **Knob 2**: Decay Time (0.001s - 2.0s)
- **Encoder**: Release Time (0.001s - 2.0s)

**Page 4: Effects**
- **Knob 1**: Distortion Amount (0.0 - 1.0)
- **Knob 2**: Chorus Rate (0.1Hz - 10Hz)
- **Encoder**: Reverb Mix (0.0 - 1.0)

#### Controls:
- **Button 1**: Preview/Trigger Note (test current settings)
- **Button 2**: Next Page (cycles through 4 pages)
- **Knob 1**: Edit first parameter on current page
- **Knob 2**: Edit second parameter on current page  
- **Encoder**: Edit third parameter on current page

#### Display Layout:
```
SYNTH EDITOR - Page X/4

Cutoff: 5000 Hz    [■■■■□□]
Resonance: 0.5     [■■■□□□]  
Env Amt: 0.3       [■■□□□□]

B1:Preview  B2:Next Page  Enc:Mode
```

#### Parameter Persistence:
- **All changes are immediately applied** to the synth
- **Changes persist across mode switches** (Play/Edit/Synth Editor)
- **Sequencer playback uses the edited synth parameters**
- **No "save" needed** - changes are live and permanent

#### LED Indication:
- **LED 1**: Purple (Synth Editor mode)
- **LED 2**: Red if note is currently playing (envelope active)

---

### ⏱️ **TEMPO MODE** (Special Access)
**Access**: Hold Button 1 + Press Button 2 from Play Mode
**Display**: Shows tempo, scale, and adjustment instructions

#### Controls:
- **Main Encoder**: Adjust tempo (60-240 BPM)
- **Encoder Click**: Return to Play Mode
- **Button 1**: Return to Play Mode
- **Knob 1**: Fine tempo adjustment
- **Knob 2**: Change scale (Chromatic → Major → Minor)

#### LED Indication:
- **LED 1**: Yellow (Tempo mode)
- **LED 2**: Red if current step is active, off if inactive

---

## Musical Features

### Note Range & Scale System
The sequencer supports three scales with root note C:

#### **Chromatic Scale** (All notes)
- **12 notes per octave**: C, C#, D, D#, E, F, F#, G, G#, A, A#, B
- **Range**: C1 to C5 (49 notes total)
- **Knob 1**: Cycles through all 12 notes per octave

#### **Major Scale** (C Major)
- **7 notes**: C, D, E, F, G, A, B
- **Knob 1**: Cycles through only the 7 major scale notes
- **Auto-snap**: Existing notes automatically snap to nearest major scale note

#### **Minor Scale** (C Minor)
- **7 notes**: C, D, Eb, F, G, Ab, Bb
- **Knob 1**: Cycles through only the 7 minor scale notes
- **Auto-snap**: Existing notes automatically snap to nearest minor scale note

#### **Scale Selection**
- **Tempo Mode**: Use Knob 2 to select scale (Chromatic → Major → Minor)
- **Auto-snap**: When changing scales, all existing notes automatically snap to the nearest note in the new scale

### Step Parameters
Each step can have:
- **Pitch**: Any note from C1 to C5 (29 notes total)
- **Decay**: How long the note sustains (0.0-1.0)
- **Active/Inactive**: Whether the step plays
- **Accent**: Whether the step plays louder (Button 1)

### Global Parameters
- **Tempo**: 60-240 BPM
- **Filter**: Low-pass filter cutoff
- **Waveform**: Triangle wave (default, editable in Synth Editor)

---

## Quick Reference Card

| Action | Control |
|--------|---------|
| **Switch Modes** | Encoder Click (Edit ↔ Play ↔ Synth Editor) |
| **Navigate Steps** | Main Encoder |
| **Start/Stop Pattern** | Button 2 (Play Mode) |
| **Toggle Step** | Button 2 (Edit Mode) |
| **Set Pitch** | Knob 1 (Edit Mode) |
| **Set Decay** | Knob 2 (Edit Mode) |
| **Toggle Accent** | Button 1 (Edit Mode) |
| **Set Tempo** | Knob 1 (Play Mode) |
| **Set Filter** | Knob 2 (Play Mode) |
| **Next Synth Page** | Button 2 (Synth Editor Mode) |
| **Preview Synth** | Button 1 (Synth Editor Mode) |
| **Tempo Mode** | Hold B1 + Press B2 (from Play) |
| **Change Scale** | Knob 2 (in Tempo Mode) |
| **Return to Play** | Button 1 (from any mode) |

*B1 = Button 1, B2 = Button 2*

---

## How It Works

### Edit Mode
1. Use encoder to select a step (1-16)
2. Turn Knob 1 to set the pitch (C1-C5 range)
3. Turn Knob 2 to set the decay time
4. Press Button 2 to turn the step on/off
5. Press Button 1 to toggle accent for the step
6. Click encoder to switch to Play Mode

### Play Mode
1. Press Button 2 to start pattern playback
2. The sequencer automatically plays through all 16 steps
3. Only active steps will trigger sounds
4. Use Knob 1 to adjust tempo
5. Use Knob 2 to adjust filter cutoff
6. Press Button 2 again to stop playback
7. Click encoder to switch to Synth Editor Mode

### Synth Editor Mode
1. Use Button 2 to cycle through 4 parameter pages
2. Use Knob 1, Knob 2, and Encoder to edit parameters
3. Press Button 1 to preview/trigger a note with current settings
4. All changes apply immediately and persist across modes
5. Click encoder to return to Edit Mode

### Tempo Mode
1. Hold Button 1 and press Button 2 from Play Mode
2. Use encoder to adjust tempo
3. Use Knob 1 for fine tempo adjustment
4. Use Knob 2 to change scale (Chromatic → Major → Minor)
5. Click encoder or press Button 1 to return to Play Mode

### Audio Chain
- **Oscillator**: Triangle wave (editable in Synth Editor)
- **Envelope**: Attack/Decay envelope (editable in Synth Editor)
- **Filter**: Moog ladder filter (editable in Synth Editor)
- **Effects**: Distortion, Chorus, Reverb (editable in Synth Editor)
- **Output**: Stereo audio

---

## Tips for Best Results

1. **Start Simple**: Create a basic 4-step pattern first
2. **Use Pentatonic**: All notes sound good together
3. **Vary Decay**: Different decay times create rhythm
4. **Test Playback**: Use start/stop to hear your pattern
5. **Adjust Tempo**: Find the right speed for your pattern
6. **Use Filter**: Add movement with filter cutoff changes
7. **Shape Your Sound**: Use Synth Editor to customize the overall character
8. **Preview Changes**: Use Button 1 in Synth Editor to test parameter changes

---

## Troubleshooting

### No Sound
- Check if steps are active (LED 2 should be red)
- Verify pattern is playing (LED 1 should be bright green)
- Check tempo is not too slow
- Try stopping and starting the pattern
- Check Synth Editor parameters (especially filter cutoff)

### Controls Not Working
- Make sure you're in the right mode
- Check encoder direction (clockwise/counter-clockwise)
- Verify button presses are registered (LED changes)
- Try encoder click for mode switching

### Pattern Not Playing
- Press Button 2 in Play Mode to start
- Check that at least one step is active
- Verify tempo is reasonable (60-240 BPM)
- Try stopping and starting again

### Synth Editor Issues
- Use Button 2 to cycle through pages
- Check that parameters are within valid ranges
- Use Button 1 to preview changes
- Verify changes persist when switching modes

### Display Issues
- Ensure OLED display is properly connected
- Check I2C connections
- Verify power supply is stable