// Daisy SPI Test Receiver (Daisy = SPI Slave)
#include "daisy_pod.h"
#include "daisysp.h"

using namespace daisy;
using namespace daisysp;

DaisyPod hw;
SpiHandle spi;
uint8_t spi_rx_buffer[1];
Oscillator osc;
bool gate = false;

void InitSynth(float sr)
{
    osc.Init(sr);
    osc.SetWaveform(Oscillator::WAVE_SIN);
    osc.SetFreq(220.0f);
    osc.SetAmp(0.5f);
}

void InitSPI()
{
    SpiHandle::Config cfg;
    cfg.periph        = SpiHandle::Config::Peripheral::SPI_1;
    cfg.mode          = SpiHandle::Config::Mode::SLAVE;
    cfg.direction     = SpiHandle::Config::Direction::TWO_LINES_RX_ONLY;
    cfg.datasize      = 8;
    cfg.clock_polarity  = SpiHandle::Config::ClockPolarity::LOW;
    cfg.clock_phase     = SpiHandle::Config::ClockPhase::ONE_EDGE;
    cfg.nss           = SpiHandle::Config::NSS::HARD_INPUT;
    cfg.pin_config.sclk = {DSY_GPIOA, 5}; // SCK
    cfg.pin_config.miso = {DSY_GPIOA, 6}; // Not used (receive only)
    cfg.pin_config.mosi = {DSY_GPIOA, 7}; // MOSI
    cfg.pin_config.nss  = {DSY_GPIOA, 4}; // SS

    spi.Init(cfg);
    spi.DmaReceive(spi_rx_buffer, 1, NULL, NULL, NULL);
}

void ProcessSPI()
{
    // If we received a new byte:
    if(spi_rx_buffer[0] == 0x01)
    {
        gate = true;
        hw.led1.Set(0.0f, 1.0f, 0.0f); // green
        hw.UpdateLeds();
        System::Delay(100);
        gate = false;
        spi_rx_buffer[0] = 0x00; // clear byte
    }
}

void AudioCallback(AudioHandle::InterleavingInputBuffer in,
                   AudioHandle::InterleavingOutputBuffer out,
                   size_t size)
{
    for(size_t i = 0; i < size; i += 2)
    {
        float sig = gate ? osc.Process() : 0.0f;
        out[i] = sig;
        out[i + 1] = sig;
    }
}

int main()
{
    float samplerate;
    hw.Init();
    hw.SetAudioBlockSize(4);
    samplerate = hw.AudioSampleRate();
    InitSynth(samplerate);
    InitSPI();
    hw.StartAudio(AudioCallback);

    while(1)
    {
        ProcessSPI();
        System::Delay(1);
    }
}