#include <SquareOscillator.h>

SquareOscillator::SquareOscillator(int sample_rate, float frequency) { reset(sample_rate, frequency); }

SquareOscillator::SquareOscillator() { reset(kDefaultSampleRate, kDefaultFrequency); }

void SquareOscillator::reset(int sample_rate, float frequency) {
    _sample_rate = sample_rate;
    _frequency = frequency;

    _phase = 0.0f;

    // Cycles per Sample change is cycles per sec (frequency) / samples per sec (sample_rate)
    _delta_phase = _frequency / static_cast<float>(_sample_rate);
}

void SquareOscillator::processAudio(float *output, const size_t num_samples) {
    for (size_t i = 0; i < num_samples; i++) {
        // Ramp is a linear output with the given slope, crossing 0 at the midway point (phase = 0.5)
        *output = _phase < 0.5f ? -1.0f : 1.0f;

        // Increment write pointer
        output++;

        // Increment phase
        _phase += _delta_phase;
        while (_phase >= 1.0f) {
            _phase -= 1.0f;
        }
    }
}
