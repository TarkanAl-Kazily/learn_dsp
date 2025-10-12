#include <SawOscillator.h>

SawOscillator::SawOscillator(int sample_rate, float frequency) { reset(sample_rate, frequency); }

SawOscillator::SawOscillator() { reset(kDefaultSampleRate, kDefaultFrequency); }

void SawOscillator::reset(int sample_rate, float frequency) {
    _sample_rate = sample_rate;
    _frequency = frequency;

    _phase = 0.0f;

    // Slope of ramp is growth per cycle (2.0)
    _ramp_slope = 1.0f;

    // Cycles per Sample change is cycles per sec (frequency) / samples per sec (sample_rate)
    _delta_phase = _frequency / static_cast<float>(_sample_rate);
}

void SawOscillator::processAudio(float *output, const size_t num_samples) {
    for (size_t i = 0; i < num_samples; i++) {
        // Ramp is a linear output with the given slope, crossing 0 at the midway point (phase = 0.5)
        *output = _ramp_slope * (_phase - 0.5f);

        // Increment write pointer
        output++;

        // Increment phase
        _phase += _delta_phase;
        while (_phase >= 1.0f) {
            _phase -= 1.0f;
        }
    }
}
