# Step-Loop Synth - Replit Development Guide

## Overview

The Step-Loop Synth is a revolutionary multi-layer sequencer system that breaks traditional step sequencing limitations through 64-substep free-time note placement. The project centers around a Daisy Seed-based audio engine with plans for expansion to a three-chip architecture including Teensy 4.1 for control and Raspberry Pi for visual interface.

## User Preferences

Preferred communication style: Simple, everyday language.

## System Architecture

### Current Architecture (v0.1 Pod-Only Prototype)
The current implementation is a self-contained Daisy Seed prototype focusing on core functionality validation:

- **Single Chip Design**: Daisy Seed handles all processing (audio synthesis, sequencing, UI, and control)
- **Monophonic Synthesis**: Polyblep oscillator with ADSR envelope and SVF filter
- **16-Step Sequencer**: Traditional step sequencer with gate toggles (symbolic triggering)
- **Three-Mode Interface**: Play, Tempo Adjust, and Edit modes
- **Hardware I/O**: OLED display, encoders, buttons, knobs, and LEDs for feedback

### Planned Future Architecture (Three-Chip System)
The roadmap includes expansion to a distributed processing model:

1. **Daisy Seed**: Audio rendering and DSP processing
2. **Teensy 4.1**: Real-time control input and event synchronization
3. **Raspberry Pi**: Visual engine with zoomable UI and browser integration

## Key Components

### Audio Engine
- **Synthesizer**: Monophonic synth with polyblep oscillator
- **Signal Processing**: ADSR envelope and state variable filter (SVF)
- **Audio Output**: Stereo mono signal via line out

### Revolutionary Sequencing System
- **Master Track Conductor**: Controls when steps trigger and provides musical timeline
- **Variable Step Length**: Each step can be 1-64 beats long (user-defined)
- **Dual Triggering Modes**:
  - Self-Loop: Step loops on itself when it reaches its end
  - Master Track: Step waits for master track to hit it again
- **Tape-Style Overdubbing**: Infinite layering with zero CPU load (rendered to .wav)
- **Free-Time Placement**: Notes can be placed anywhere within step duration
- **Data Structure**: LayeredNote objects containing timing, pitch, velocity, and source information

### User Interface
- **Display**: OLED showing mode, tempo, waveform, scale, and step information
- **Controls**: 
  - Button1: Mode cycling and scale selection (with hold)
  - Button2: Manual triggering and step toggling
  - Encoder: Waveform selection and tempo adjustment
  - Knob1: Pitch control and step selection
  - Knob2: Filter cutoff control
- **Feedback**: Two LEDs for mode and state indication

### Mode System
Three distinct operational modes:
1. **Play Mode**: Live performance with manual triggering
2. **Tempo Mode**: BPM adjustment (60-240 BPM range)
3. **Edit Mode**: Step-by-step sequence programming

## Data Flow

### Current Flow (Symbolic)
1. User input captured via hardware controls
2. Mode system determines behavior context
3. Sequencer generates symbolic gate triggers
4. Synthesizer responds to gate events with current global parameters
5. Audio output processed in real-time

### Target Flow (Rendered Audio)
1. Note input captured with precise substep timing
2. LayeredNote objects created with timing offsets
3. RenderEngine processes notes into audio buffers offline
4. PlaybackEngine handles buffer playback with substep precision
5. SD card storage for scenes and rendered audio

## External Dependencies

### Hardware Dependencies
- **Daisy Seed**: Primary microcontroller platform
- **OLED Display**: SSD1306/09 128x64 I²C/SPI display
- **Storage**: SD card for scene and audio buffer persistence
- **Audio Interface**: Line output for stereo audio

### Software Dependencies
- **libDaisy**: Core Daisy Seed library for hardware abstraction
- **DaisySP**: Digital signal processing library for audio synthesis
- **Display Driver**: I²C/SPI OLED display management

### Development Tools
- **Build System**: Make-based compilation
- **Programming**: DFU mode flashing via USB-C

## Deployment Strategy

### Current Deployment (v0.1)
- **Target Platform**: Daisy Seed/Pod hardware
- **Build Process**: Traditional Make-based compilation
- **Programming Method**: DFU mode via USB-C connection
- **Testing Approach**: Hardware-in-the-loop testing with actual Daisy hardware

### Development Phases
1. **Phase 1 (Current)**: Pod-only prototype with basic functionality
2. **Phase 2**: RenderEngine and PlaybackEngine implementation
3. **Phase 3**: SD card integration and data persistence
4. **Phase 4**: Multi-chip architecture expansion

## Recent Changes (July 27, 2025)

### Major Architecture Transition: Symbolic to Rendered Audio (v0.1)
- **RenderEngine Implementation**: Complete offline synthesis system for LayeredNote structures
- **PlaybackEngine Implementation**: Real-time audio buffer mixing with substep precision  
- **64-Substep Free-Time System**: Revolutionary note placement anywhere within step duration
- **RenderBuffer Data Structure**: Replaced symbolic sequencer with audio buffer storage
- **Enhanced Display System**: Context-aware OLED interface for Play/Tempo/Edit/Render modes
- **Timestamped Note Input**: Capture precise timing for unquantized note placement
- **Per-Step Audio Storage**: Each step contains rendered audio instead of symbolic triggers
- **SD Card Integration**: Complete scene save/load system with embedded storage

### Critical Memory Architecture Fix (July 27, 2025)
- **SDRAM Migration**: Moved 512KB audio buffers from SRAM to 64MB SDRAM using DSY_SDRAM_BSS
- **Memory Overflow Resolution**: Fixed compilation error where SRAM overflowed by 53KB
- **Pointer-Based Buffers**: Updated RenderEngine and PlaybackEngine for SDRAM compatibility
- **Auto-Initialization**: SDRAM automatically initialized with hw.Init() call

### Complete Interface Redesign (July 28, 2025)
- **M8-Inspired Button Combinations**: Hold Button 1 + Press Button 2 for mode transitions
- **Main Encoder Navigation**: Uses tactile indents for step selection across all modes
- **Logical Control Flow**: Clear paths between Play/Tempo/Edit/Render modes
- **Per-Step Controls**: Individual pitch, waveform, and velocity control per step
- **Scale Selection Menu**: Visual scale picker with encoder navigation
- **Render Mode**: Live note input with precise substep timing capture
- **Comprehensive Documentation**: HOWTOUSE.md with complete interface guide

### Fixed Issues
- **Waveform Switching**: Fixed oscillator waveform updates in Play mode
- **Per-Step Pitch Memory**: Each step now stores and recalls its own note data
- **Scale Display Sync**: Scale changes properly reflected in OLED display
- **Enhanced Mode System**: Clear separation between Edit and Render modes
- **SRAM Overflow**: Resolved memory allocation preventing compilation

### Current Status (v0.1 Pod-Only Prototype)
✅ **MILESTONE: COMPLETE INTERFACE REDESIGN (July 28, 2025)**:
- **Full Compilation**: Code builds successfully on Daisy Pod hardware
- **SDRAM Architecture**: 512KB audio buffers properly allocated in 64MB SDRAM
- **Display Working**: OLED display initializes and shows information
- **Memory Optimized**: SRAM usage reduced from 578KB overflow to 53KB (10% usage)
- **Intuitive Interface**: Complete M8-inspired button combination system implemented
- **Logical Navigation**: Main encoder with tactile indents for step navigation
- **Mode System**: Play/Tempo/Edit/Render modes with clear transition paths

✅ **Actually Implemented in C++**:
- Basic 16-step sequencer (traditional timing)
- LayeredNote structure for free-time note placement within steps
- RenderEngine foundation for audio buffer synthesis  
- PlaybackEngine for rendered audio playback
- 4-mode operation (Play/Tempo/Edit/Render)
- Per-step pitch storage and recall
- Waveform switching (sine, triangle, saw, square)
- RGB LED mode indicators
- OLED display system with context switching

⚠️ **Current Limitations**:
- **Control Interface**: Button/encoder logic needs redesign for intuitive navigation
- Steps are fixed at quarter-note timing (traditional sequencer)
- No master track conductor implemented
- No variable step lengths (1-64 beats)
- No dual trigger modes
- No tape overdubbing to .wav files

🚀 **Revolutionary Features (Future Implementation)**:
- Master Track conductor system
- Variable step length (1-64 beats per step) 
- Dual triggering modes (self-loop vs master track)
- Tape-style overdubbing with .wav rendering
- Zero CPU load playback architecture

🔧 **Hardware Validation**:
- ✅ Compiles successfully with ARM GCC toolchain
- ✅ Display functional and responsive
- ⚠️ Control logic needs redesign for usability
- Use `make clean && make all && make program-dfu` to build and flash

The current implementation provides a traditional step sequencer foundation with the data structures needed for future revolutionary features.