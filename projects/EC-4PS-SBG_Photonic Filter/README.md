[← Portfolio](../../README.md) · 04 / Photonics

# Sampled Bragg grating filters

**University of Glasgow summer research** · July–August 2025

Supervised by Professor Lianping Hou and Dr. Simeng Zhu

`MATLAB` · `Transfer-matrix method` · `Optical measurements` · `Python`

How does the position of a phase shift affect a filter’s passband? I explored this question in a MATLAB transfer-matrix model. In the lab, I helped connect and adjust the optical path and plotted spectra from two existing devices.

[Experimental spectra](#experimental-spectra) · [Plotting example](#plotting-example) · [Python source](demo/Lab_Data.py)

## Modeling

I reproduced the reference model from my supervisors’ MATLAB code, then varied the grating structure, phase-shift positions and chirp parameters. Moving a phase shift changed the passband position in simulation. I observed the shift qualitatively and did not derive a calibrated tuning law.

## Experimental spectra

I processed the measurements in Python and prepared an English research report. Both samples came from the research group’s existing collection, so the spectra document the lab work separately from the model variations.

[![First sample with a group of narrow spectral features near 1550 nm](assets/experimental-spectrum-1.png)](assets/experimental-spectrum-1.png)

*Sample 1 · Summer research report, page 11, Figure 8. The closely spaced features near 1550 nm are visible in the measured trace.*

[![Second sample’s measured spectral response from the Glasgow research report](assets/experimental-spectrum-2.png)](assets/experimental-spectrum-2.png)

*Sample 2 · Page 11, Figure 9. Both figures preserve the original axis labels. Interpreting the vertical values as insertion loss would require the raw data and a reference measurement.*

## Plotting example

The [Python example](demo/Lab_Data.py) reads a [synthetic spectrum](demo/synthetic_spectrum.csv) and produces a labeled plot with pandas, Matplotlib and Seaborn. With your Python environment active, run these commands in the [demo directory](demo/).

```sh
pip install -r requirements.txt
python Lab_Data.py
```

The script writes `synthetic-spectrum.png` next to the CSV. The example illustrates the plotting workflow only. The experimental data, core MATLAB models and full research report remain private.

---

[← PT100 sensor interface](../DIC_Sensor_Interface/README.md) · [All projects](../../README.md) · [Vehicle radar and display →](../TDPS_Radar_Display/README.md)
