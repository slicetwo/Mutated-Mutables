#!/usr/bin/env python3
# Generates the Random mode distribution tables.
#
# Copyright 2026 Zelikovich. MIT license (same terms as the rest of Peaks /
# Dead Man's Catch; see the copyright notice in any peaks/*.cc file).
# Generates small inverse-CDF tables for the Random mode's Spread knob.
import numpy as np
N = 65
def icdf_beta(a, n=N, grid=200001):
    x = np.linspace(0, 1, grid)[1:-1]
    pdf = x**(a-1) * (1-x)**(a-1)
    cdf = np.concatenate([[0], np.cumsum(pdf)]); cdf /= cdf[-1]
    xs = np.concatenate([[0], x])
    u = np.linspace(0, 1, n)
    q = np.interp(u, cdf, xs); q[-1] = 1.0
    return q
bell = icdf_beta(4.0)      # Marbles-like bell (spread at its noon)
ushape = icdf_beta(0.35)   # values pushed toward the extremes
def fmt(name, q):
    vals = ', '.join(str(int(round(v * 32767))) for v in q)
    return f'const int16_t {name}[{N}] = {{\n  {vals}\n}};\n'
print(fmt('lut_random_bell_icdf', bell) + fmt('lut_random_extremes_icdf', ushape))
