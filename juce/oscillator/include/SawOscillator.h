// Copyright 2025 Tarkan Al-Kazily

#include <cstdlib>

class SawOscillator {
   public:
    SawOscillator();
    SawOscillator(int sample_rate, float frequency);

    /**
     * @brief Output the next num_samples of the Saw Wave oscillator pattern
     *
     * @param output output buffer. Single channel samples ranging -1.0f and 1.0f
     * @param num_samples Length of output
     */
    void processAudio(float *output, const size_t num_samples);

    void reset(int sample_rate, float frequency);

   private:
    /**
     * @brief Portion of cycle the oscillator is currently in
     */
    float _phase{};
    /**
     * @brief Rate of change of _phase per sample
     */
    float _delta_phase{};
    /**
     * @brief Frequency in Hz of oscillator
     */
    float _frequency{};
    /**
     * @brief Rate of change for the saw slope
     */
    float _ramp_slope{};
    /**
     * @brief DSP sample rate in samples per sec
     */
    int _sample_rate{};

    static constexpr float kDefaultFrequency = 440.0f;
    static constexpr float kDefaultSampleRate = 48000;
};
