# Bandlimited Impulse Train Synthesis

Aliasing is a problem when generating idealized waveforms with infinitely high harmonics in a discrete time system, due to the high harmonics exceeding the nyquist sampling "folding over" and interfering with the overall timbre.

The generation of bandlimited waveforms is therefore important in order to avoid introducing these aliasing frequencies when creating sound.

Bandlimited Impulse Train Synthesis (BLIT) is a method of generating bandlimited waveforms using impulse signals.

## Impulse Trains

The impulse signal, also known as the Dirac delta function, is the function:

```
delta(x) = { 0,    x \= 0
           { inf,  x == 0
```

This function takes on an infinitely high spike at x = 0 but is zero everywhere else, and maintains that the integral of the delta function over the reals equals 1.

An impulse train, also called a Dirac comb, is an infinitely periodic series of impulses spaced at intervals T.

```
W_T(t) = sum { delta(t - kT) } for k in -inf to inf
```

When T is equal to the sampling period (1 / F_S) then the impulse train spikes perfectly overlap in the discrete sampling domain. Because of this, impulse trains have a close relationship to digital sampling and can represent sampling a continuous function through multiplication:

```
W_T(t) x(t) = x(t) [ sum { delta(t - kT) } ] for k in -inf to inf
            = sum { x(t) delta(t - kT) } for k in -inf to inf
            = sum { x(kT) delta(t - kT) } for k in -inf to inf
```

Here, delta(t - kT) is zero everywhere except when t = kT. Therefore the final sampled signal form of `x(t)` will be the values at `x(kT)`, with 0 everywhere else.

Multiplication in the time domain is equivalent to convolution in the frequency domain.

# References:

https://quod.lib.umich.edu/i/icmc/bbp2372.1996.101/--alias-free-digital-synthesis-of-classic-analog-waveforms?rgn=main;view=fulltext

https://ccrma.stanford.edu/~stilti/papers/blit.pdf

https://en.wikipedia.org/wiki/Dirac_comb

https://forums.parallax.com/discussion/175156/anti-aliased-square-wave-synthesis-demo-blit

https://www.youtube.com/watch?v=lpM4Tawq-XU
