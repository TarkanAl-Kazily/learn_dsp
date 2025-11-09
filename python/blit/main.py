# Copyright 2025 Tarkan Al-Kazily

import argparse
import sys
import wave
import math
import numpy as np
from typing import Any

from pathlib import Path

# Classes

class Buffer:
    """
    Simple ring buffer supporting inserting and retrieving sample elements by a rolling index.
    """

    def __init__(self, size: int=128, init_val : Any = 0.0):
        """
        Constructor.

        Args:
            size: Maximum depth of the buffer.
        """
        self._list = [init_val for i in range(size)]
        self._index = 0  # Write index

    def insert_next(self, val: Any):
        self._list[self._index] = val
        self._index += 1
        self._index = self._index % len(self._list)

    def get(self, index: int) -> Any:
        """
        Args:
            index: Must be negative

        Returns:
            Element at index
        """
        _index = self._index + index
        _index = _index % len(self._list)
        return self._list[_index]

class BlitOscillator:
    """
    A bandwidth limited basic oscillator (saw or square) synthesized using impulse train synthesis (BLIT).

    Attributes: 
        BLIT_SAW: 
        BLIT_SQUARE: 
    """
    TYPE_SAW = 0
    TYPE_SQUARE = 1

    NUM_BLITS = 256  # Number of unique blits to pre-render
    INTEGRAL_BUFFER_LEN = 32  # Number of samples in temporary integrator buffer
    BLIT_LEN = 16  # Number of samples in pre-rendered blit functions

    def __init__(self, type, sampling_rate):
        self._type = type

        self._sampling_rate = sampling_rate

        self._phase = 0  # current sample count
        self._polarity = 1.0  # pos / neg phase of square wave
        self._last_edge = 0.0
        self._frequency = 0.0
        self._output_buffer = Buffer(size = 1)
        self._blit_buffer = [0.0 for i in range(BlitOscillator.INTEGRAL_BUFFER_LEN)]
        self._use_blit_buffer = False
        self._blit_buffer_index = 0

        # TODO: Setup data structures here
        self._blits = []
        for i in range(BlitOscillator.NUM_BLITS):
            self._blits.append(self.blit_table(float(i) / float(BlitOscillator.NUM_BLITS)))

    def reset(self, frequency: float, sync: bool = True):
        """
        Reset the oscillator with a new frequency and optionally sync to start of waveform.

        Args:
            frequency: Tone of oscillator
            sync: Reset oscillator to initial phase
        """

        self._frequency = frequency
        if sync:
            self._phase = 0
            self._polarity = 1.0


    def render(self, n_samples: int) -> list[float]:
        """
        Generate the next n_samples of the oscillator waveform as a list, with samples ranging from 0 to 1.

        Args:
            n_samples: number of samples to render

        Returns:
            List of rendered wav samples
        """

        # The next phase reset is fully within our ring buffer size, so initialize the blit buffer
        if self.get_next_period() - self._phase < BlitOscillator.INTEGRAL_BUFFER_LEN - BlitOscillator.BLIT_LEN:
            self.fill_blit_buffer()
            self._last_edge = self.get_next_period()

        result = []

        for i in range(n_samples):
            output = self._output_buffer.get(-1) * 0.9999

            if self._use_blit_buffer:
                output += self._blit_buffer[self._blit_buffer_index]
                self._blit_buffer_index += 1

            if self._blit_buffer_index >= BlitOscillator.INTEGRAL_BUFFER_LEN:
                self._use_blit_buffer = False
                self._blit_buffer_index = 0

            result.append(output)
            self._output_buffer.insert_next(output)

            self._phase += 1

        return result


    def get_next_period(self) -> float:
        """
        Returns:
            The position of the next oscillator period cycle as a float
        """

        _osc_period_samples = self._sampling_rate / self._frequency

        return self._last_edge + _osc_period_samples

    def fill_blit_buffer(self):
        """
        Prepare internal buffer with the appropriate BLIT samples in the appropriate index for the next cycle edge.
        """
        remainder = self.get_next_period() - int(self.get_next_period())
        which_blit = int(remainder * BlitOscillator.NUM_BLITS)
        blit = self._blits[which_blit]
        buffer_offset = int(self.get_next_period()) - self._phase

        self._use_blit_buffer = True
        self._blit_buffer_index = 0
        self._blit_buffer = [0.0 for i in range(BlitOscillator.INTEGRAL_BUFFER_LEN)]

        for i in range(len(blit)):
            self._blit_buffer[buffer_offset + i] = blit[i] * self._polarity

        self._polarity = -self._polarity

    def blit_table(self, sample_offset: float) -> list[float]:
        """
        Args:
            sample_offset: 

        Returns:
            The blit table (length BLIT_LEN) that is starting at sample_offset
        """
        result = []

        for i in range(BlitOscillator.BLIT_LEN):
            pi_x = sample_offset + i - (BlitOscillator.BLIT_LEN / 2)
            pi_x = pi_x * math.pi

            if pi_x == 0:
                result.append(1.0)
            else:
                result.append(math.sin(pi_x) / pi_x)

        return result

# Main functions

def parse_args():
    parser = argparse.ArgumentParser()

    parser.add_argument("--frequency", "-f", help="frequency", type=float, default = 440.0)
    parser.add_argument("--duration", "-d", help="duration seconds", type=float, default = 1.0)
    parser.add_argument("--out", "-o", help="output file", type=Path, default = "out.wav")
    parser.add_argument("--sample-rate", help="sample rate", type=int, default = 48000)
    
    return parser.parse_args()

def prepare_wav_file(f, sample_rate):
    f.setframerate(sample_rate)
    f.setnchannels(1)
    f.setsampwidth(2)

def main(args):
    osc = BlitOscillator(BlitOscillator.TYPE_SQUARE, args.sample_rate)

    osc.reset(args.frequency, sync = True)

    block_size = 1

    wav = []
    samples = int(args.duration * args.sample_rate)
    while samples > 0:
        to_render = block_size if samples > block_size else samples
        wav += osc.render(to_render)
        samples -= to_render

    np_wav = np.asarray([w * (2 ** 14) for w in wav], dtype=np.int16)

    with wave.open(str(args.out), 'wb') as f:
        prepare_wav_file(f, args.sample_rate)
        f.writeframes(np_wav)

    return 0

if __name__ == "__main__":
    sys.exit(main(parse_args()))
