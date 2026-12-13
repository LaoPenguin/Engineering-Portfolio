[← Portfolio](../../README.md) · [GFET study](README.md) / Technical notes

# GFET model assumptions and interpretation

The 2024 study used the electrical simulations and figures below. The discussion of readout methods and noise draws on literature reviewed in October 2026.

## Simulation inputs

| Record | What it shows |
| --- | --- |
| ATLAS 2D and 3D decks | Both use a semiconductor material with `user.default=poly`, `eg300=0` and `mun=mup=450` in the graphene region. |
| Material above the channel | The 2D model uses a user-defined sample region. The 3D model uses air. |
| Bias settings | Gate or drain sweeps from −5 to +5 V in 0.1 V increments. |
| Console output | Two sets of eight drain-bias points from 0.5 to 1.2 V, with gate biases of 0.7 and 0.9 V. |

The carrier mobilities were specified in the input decks. A current minimum cannot establish a mobility maximum, and the zero-bandgap approximation alone cannot validate graphene transport against a fabricated device.

The original electrical decks remain private. They include overlapping regions in the 2D model and an empty `user.default=` field in the 3D air definition. The precise deck revision and current normalization behind each console record are unresolved. The simulations have not been rerun for this portfolio.

## Current response and noise

For a fixed drain–source voltage, the local slope of a transfer curve gives the transconductance.

$$
g_m = \left.\frac{\partial I_D}{\partial V_G}\right|_{V_{DS}}
$$

If a perturbation acts as a small effective gate-voltage shift, the first-order change in drain current is

$$
\Delta I_D \approx g_m\,\Delta V_{G,\mathrm{eff}}.
$$

At a smooth minimum this slope approaches zero. For a fixed-bias current readout, the steeper parts of the curve can therefore give a larger current change. [Soikkeli et al.](https://doi.org/10.1021/acsaelm.3c00706) discuss this response in a measured GFET array with CMOS readout.

The measurement scheme also matters. [Fu et al.](https://doi.org/10.1126/sciadv.1701247) demonstrated that an ambipolar readout near charge neutrality could lower 1/f noise while retaining a sensing response. Our DC sweeps did not measure noise or compare readout schemes.

[Hwang et al.](https://doi.org/10.1038/s41467-020-15330-9) measured concentration-dependent responses and investigated ionic screening. Our project covered electrical behavior only. It did not measure biological sensitivity, response time or a detection limit.

## Thermal model

[![Archived lattice-temperature view with the original color scale](assets/thermal-view-archived.png)](assets/thermal-view-archived.png)

*Team report, page 10, Figure 12. The report lists an initial ambient temperature of 250 K. The 220–280 K legend describes the plot scale. It cannot establish the peak temperature or a trend across biases.*

Neither saved deck enables lattice heat flow or specifies thermal contacts. [Silvaco’s Giga documentation](https://silvaco.com/wp-content/uploads/product/pdf/Victory_Device_Modules_brief.pdf) describes how heat sources, heat removal and conduction couple to the device equations. Without the generating deck and its boundary conditions, the reported temperature response remains inconclusive.

## Original figures

The four images come from our team report, *基于石墨烯的生物传感芯片设计*, presented on September 25, 2024.

| Report location | Original figure |
| --- | --- |
| p. 7, Fig. 4 | [Transfer curves](assets/transfer-characteristics.png) |
| p. 7, Fig. 5 | [Output curves](assets/output-characteristics.jpg) |
| p. 9, Fig. 11 | [Device cross-section](assets/device-field-view.jpg) |
| p. 10, Fig. 12 | [Temperature view](assets/thermal-view-archived.png) |

## References

- M. Soikkeli et al. [Wafer-Scale Graphene Field-Effect Transistor Biosensor Arrays with Monolithic CMOS Readout](https://doi.org/10.1021/acsaelm.3c00706). *ACS Applied Electronic Materials* 5, 4925–4932 (2023).
- W. Fu et al. [Biosensing near the neutrality point of graphene](https://doi.org/10.1126/sciadv.1701247). *Science Advances* 3, e1701247 (2017).
- M. T. Hwang et al. [Ultrasensitive detection of nucleic acids using deformed graphene channel field effect biosensors](https://doi.org/10.1038/s41467-020-15330-9). *Nature Communications* 11, 1543 (2020).
- Silvaco. [Giga — Device Thermal Analysis Simulation Module](https://silvaco.com/wp-content/uploads/product/pdf/Victory_Device_Modules_brief.pdf). *Victory Device Modules*, p. 2.

[← Return to the GFET study](README.md)
