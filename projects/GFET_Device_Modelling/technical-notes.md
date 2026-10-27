# GFET: Model Assumptions and Evidence Notes

[Project overview →](README.md)

This note separates the 2024 project evidence from technical interpretation added when preparing the portfolio in October 2026. The literature below supports the interpretation; its experimental results are not results of this project.

## What the retained models establish

The local reference archive contains two ATLAS input decks, `222222.in` and `333333.in`, two console-output transcripts saved as `gate07.docx` and `gate09.docx`, working spreadsheets, screenshots, the team report, and a presentation dated 25 September 2024.

| Item | What is directly present | Interpretation |
| --- | --- | --- |
| Material representation | `user.group=semiconductor`, `user.default=poly`, `eg300=0`, `mun=mup=450` for the graphene-labelled region | A user-defined semiconductor approximation. Setting the bandgap to zero does not by itself establish graphene-specific transport physics. |
| Electrical sweeps | Gate or drain sweep from −5 to +5 V, using 0.1 V steps | A defined bias-characterisation procedure; successful completion of every intended step has not been independently rechecked. |
| 2D/3D variants | Central upper region is a user-defined “sample” semiconductor in 2D and air in 3D | The input decks differ in materials as well as dimensionality. |
| Console records | Drain-bias points from 0.5 to 1.2 V at gate biases of 0.7 and 0.9 V | Recorded electrical outputs; their exact mapping to the surviving deck revisions and current normalisation is unresolved. |
| Thermal result | Temperature image and qualitative discussion in the report | A historical result whose generating thermal deck and boundary conditions are not retained in the supplied files. |

The input decks have not been rerun. In particular, the 3D air-material declaration contains an empty `user.default=` field, and the 2D definition contains overlapping upper material regions. Their interpretation and compatibility with the original simulator version require checking before any claim of reproducibility.

## Current minimum, mobility, and sensitivity

The original report connects the 0.5–1.2 V gate-bias interval with high mobility and optimum biosensing performance. The portfolio retains the interval as a range investigated by the team, while narrowing the conclusion for three reasons:

1. **Mobility is an input in the retained decks.** The parameters `mun` and `mup` are both specified as 450. No mobility extraction or comparison establishes a bias-dependent mobility maximum.
2. **A terminal-current minimum is not a complete material validation.** The archive does not establish that the simplified material reproduces graphene's density of states, charge-neutrality behaviour, or measured transport over the investigated biases.
3. **Electrical modulation and biosensing performance require different evidence.** There is no retained analyte-concentration study, binding model, noise analysis, or control experiment establishing a detection limit.

For a conventional small-signal current readout, transconductance describes the local response to gate voltage:

$$g_m = \left.\frac{\partial I_D}{\partial V_G}\right|_{V_{DS}}.$$

If a perturbation can be represented as a small effective gate-voltage shift, then locally:

$$\Delta I_D \approx g_m\,\Delta V_{G,\mathrm{eff}}.$$

This relation explains why a current minimum alone does not demonstrate maximum current responsivity. Soikkeli et al. discuss transconductance and the electrical response to biomolecular gating in an experimentally characterised GFET array. Their device results are background only; no sensitivity value is transferred to this project. [Primary paper, 2023](https://doi.org/10.1021/acsaelm.3c00706).

Bias selection also depends on noise and the measurement scheme. Fu et al. demonstrated an ambipolar readout near charge neutrality that reduced 1/f noise while retaining a sensing response. Their result is specific to that readout approach, rather than a general proof that every GFET should be biased at its DC current minimum. [Primary paper, 2017](https://doi.org/10.1126/sciadv.1701247).

Biological detection adds requirements beyond electrical bias sweeps. For example, Hwang et al. studied functionalised graphene devices with nucleic-acid targets, controls, and the influence of ionic screening. Those elements illustrate what a biosensing validation would need to address; they were not part of the demonstrated scope here. [Primary paper, 2020](https://doi.org/10.1038/s41467-020-15330-9).

## Why the thermal conclusion remains open

Neither supplied `.in` file explicitly enables a lattice heat-flow model or defines thermal contacts. The report's temperature image may therefore come from another, unarchived setup. The image cannot be reproduced from the supplied electrical decks alone.

[![Archived three-dimensional lattice-temperature view with its original colour scale](assets/thermal-view-archived.png)](assets/thermal-view-archived.png)

*Report page 10, Figure 12. The report describes an initial ambient temperature of 250 K; the retained figure has a displayed scale of 220–280 K. A colour-scale endpoint is not a verified maximum device temperature, and a single image does not establish invariance with gate bias.*

Silvaco describes its Giga thermal model in terms of heat sources, heat sinks, thermal conduction, and self-consistent coupling of device equations to lattice temperature. Those model settings and boundary conditions are needed to interpret a thermal result. See the [official Silvaco module description](https://silvaco.com/wp-content/uploads/product/pdf/Victory_Device_Modules_brief.pdf). This documentation explains the modelling requirements; it does not identify which thermal setup the team used in 2024.

A future continuation could recover the original thermal deck, check the materials and heat-removal boundaries, and compare numerical temperature changes under controlled biases. This is proposed follow-up work, not a completed project result.

## Figure provenance

All four figures were extracted unchanged from the embedded images in the supplied team report, *基于石墨烯的生物传感芯片设计*. Page numbers below are PDF page numbers. No literature figures are reproduced.

| File | Report location | What it shows |
| --- | --- | --- |
| [transfer-characteristics.png](assets/transfer-characteristics.png) | Page 7, Figure 4 | Gate-voltage sweeps at fixed drain biases |
| [output-characteristics.jpg](assets/output-characteristics.jpg) | Page 7, Figure 5 | A zoomed portion of drain-voltage sweeps |
| [device-field-view.jpg](assets/device-field-view.jpg) | Page 9, Figure 11 | 2D material regions and electric-field overlay |
| [thermal-view-archived.png](assets/thermal-view-archived.png) | Page 10, Figure 12 | Historical 3D temperature view with unresolved simulation settings |

## References

- Miika Soikkeli et al., “Wafer-Scale Graphene Field-Effect Transistor Biosensor Arrays with Monolithic CMOS Readout,” *ACS Applied Electronic Materials* (2023). [DOI: 10.1021/acsaelm.3c00706](https://doi.org/10.1021/acsaelm.3c00706).
- Wangyang Fu et al., “Biosensing near the neutrality point of graphene,” *Science Advances* 3, e1701247 (2017). [DOI: 10.1126/sciadv.1701247](https://doi.org/10.1126/sciadv.1701247).
- Michael Taeyoung Hwang et al., “Ultrasensitive detection of nucleic acids using deformed graphene channel field effect biosensors,” *Nature Communications* 11, 1543 (2020). [DOI: 10.1038/s41467-020-15330-9](https://doi.org/10.1038/s41467-020-15330-9).
- Silvaco, “Giga – Device Thermal Analysis Simulation Module,” in *Victory Device Modules*. [Official product documentation](https://silvaco.com/wp-content/uploads/product/pdf/Victory_Device_Modules_brief.pdf).
