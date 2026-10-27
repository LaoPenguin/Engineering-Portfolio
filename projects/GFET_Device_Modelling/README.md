# GFET Device Modelling and Bias Characterisation

**Context:** Undergraduate introductory research · four-person team · September 2024

**Tools:** Silvaco ATLAS, DeckBuild, TonyPlot, TonyPlot3D

**Scope:** exploratory device simulation motivated by graphene biosensing

**My role:** contributed throughout modelling, simulation, and analysis; reviewed the team report

## Overview

This project investigated how gate and drain bias affect the simulated electrical behaviour of a graphene field-effect transistor (GFET). Motivated by the use of graphene channels in biosensors, the team built simplified device models, swept terminal voltages, and examined current–voltage characteristics, calculated resistance, and field distributions.

The project provides an early device-level perspective alongside the digital IC projects in this portfolio: defining a physical structure, translating assumptions into simulator inputs, and interpreting the resulting electrical response. Its outcome is an exploratory TCAD study; fabrication and biological detection were outside the demonstrated scope.

[![Archived simulated drain-current versus gate-voltage curves at several drain biases](assets/transfer-characteristics.png)](assets/transfer-characteristics.png)

*Transfer characteristics from the team report, page 7, Figure 4. Original axes and legends are retained. These are archived simulation outputs, with broad current minima and different current levels at different drain biases.*

## My contribution

I participated throughout the technical work, from setting up the device model to interpreting the simulation outputs:

- **Modelling and simulation:** contributed to the Silvaco device setup, input-deck work, and gate/drain bias sweeps.
- **Result analysis:** participated in interpreting electrical curves, calculating effective resistance, and examining the thermal results.
- **Report review:** checked the team's written report. Its main drafting was carried out by other team members.

These were collaborative contributions within the four-person team; the figures below represent the team's archived results.

## Technical work

### Device structure and simulation setup

The workflow covered mesh definition, material regions, source/drain/gate assignment, material parameters, initial solution, bias sweeps, and visual inspection. The archive contains both 2D and 3D ATLAS input decks and corresponding report figures.

The model used a layered structure containing gold, silicon, SiO₂, and a thin region labelled graphene. The graphene region was implemented through a user-defined semiconductor material with zero bandgap and specified electron/hole mobility parameters. This was a simplified material representation, without an independently established calibration to a measured GFET.

[![Archived two-dimensional device cross-section with material labels and electric-field overlay](assets/device-field-view.jpg)](assets/device-field-view.jpg)

*Device cross-section and electric-field overlay from page 9, Figure 11. The central upper region is labelled “sample” in this 2D model. The retained 3D deck uses air in that region, so the two decks should not be treated as an otherwise identical 2D/3D comparison.*

### Controlled bias sweeps

Two complementary sweeps were used to inspect electrical behaviour:

- **Transfer characteristics:** vary gate voltage while holding drain bias fixed, to examine gate modulation of drain current.
- **Output characteristics:** vary drain voltage while holding gate bias fixed, to compare the terminal response across operating points.

The retained decks specify sweeps from **−5 to +5 V in 0.1 V increments**. The report then focuses on a **0.5–1.2 V gate-bias window** for further inspection. This interval is reported here as a studied range; the available results do not establish it as an optimum for sensing sensitivity or carrier mobility.

[![Zoomed output curves comparing drain current at different fixed gate biases](assets/output-characteristics.jpg)](assets/output-characteristics.jpg)

*Output-curve detail from page 7, Figure 5. The narrow horizontal axis shows a zoomed segment around 0.86 V drain bias, not the full sweep. The separation between traces should be read against the original axis scales.*

### Electrical analysis and the thermal question

The study used simulated voltage/current values to examine bias-dependent effective terminal resistance, calculated as **VDS / ID** at nonzero operating points. This ratio describes the model's terminal response; it is distinct from differential resistance and does not isolate intrinsic graphene-channel resistance.

Thermal behaviour was also explored because heating could matter in a liquid-based sensing application. The report recorded little visible change in its temperature plots during the investigated gate-bias variation. That result remains inconclusive: the retained electrical decks do not include the thermal setup needed to reproduce the reported temperature figure.

## Results and interpretation

The archived work documents a device-simulation workflow, families of electrical curves, resistance calculations, and field visualisation. It also leaves a useful modelling question: how much of the apparent response comes from the selected material assumptions rather than from a calibrated description of graphene?

The report's broad current minima motivated discussion of the charge-neutrality region. For sensing, however, a minimum alone does not establish the best operating point. Published GFET work relates current response to transconductance, while other readout approaches exploit operation near neutrality to reduce noise. These are supporting explanations added during portfolio preparation, rather than experiments performed in this project. See [Soikkeli et al. (2023)](https://doi.org/10.1021/acsaelm.3c00706) and [Fu et al. (2017)](https://doi.org/10.1126/sciadv.1701247).

No analyte-concentration response, detection limit, response-time measurement, or fabricated-device validation is established by this archive. The strengths of this project are the modelling process and electrical-result interpretation, with the thermal investigation retained as an open question.

**[Read the model assumptions, figure provenance, and literature notes →](technical-notes.md)**

## Available material

This page includes selected figures extracted from the team's report, *基于石墨烯的生物传感芯片设计*. The accompanying presentation is dated **25 September 2024**. The original reports, working input decks, and supporting files remain in the local reference archive; this directory contains the portfolio narrative and selected figures.

The archived simulation results have not been rerun as part of preparing this page.

[Back to the portfolio →](../../README.md)
