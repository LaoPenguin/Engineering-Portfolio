[← Portfolio](../../README.md) · 06 / Device modeling

# Graphene FET bias study

**Undergraduate research** · Four-person team · September 2024

`Silvaco ATLAS` · `DeckBuild` · `TonyPlot / TonyPlot3D`

Our team studied how a graphene field-effect transistor (GFET) model responds to gate and drain bias, with biosensing as a possible application. I helped build the models, run the sweeps and interpret the electrical and thermal plots. My teammates drafted the report, which I reviewed.

[Bias sweeps](#bias-sweeps) · [Device model](#device-model) · [Technical notes and references](technical-notes.md)

## Bias sweeps

We varied the gate voltage at fixed drain biases to examine the transfer curves. We then held the gate bias fixed and varied the drain voltage to inspect the output curves. The saved simulation inputs specify **−5 to +5 V in 0.1 V steps** for the swept terminal.

[![Simulated drain current versus gate voltage at four fixed drain biases](assets/transfer-characteristics.png)](assets/transfer-characteristics.png)

*Transfer curves · Team report, page 7, Figure 4. Each trace has a broad minimum. The curves separate visibly as the drain bias changes.*

We selected a **0.5–1.2 V gate-bias range** for closer inspection and calculated effective terminal resistance as the ratio of drain–source voltage to drain current at nonzero bias. That ratio includes the full modeled terminal response.

[![Zoomed drain current versus drain voltage at several gate biases](assets/output-characteristics.jpg)](assets/output-characteristics.jpg)

*Output curves · Page 7, Figure 5. This view covers only a few millivolts around 0.86 V drain bias. The narrow axes make the small separation between curves visible.*

## Device model

I worked on mesh and region definitions, material parameters, electrode placement and bias sweeps. The 2D and 3D structures included gold, silicon, SiO₂ and a thin layer representing graphene. We used a simplified semiconductor model with a zero bandgap and specified electron and hole mobilities.

[![Two-dimensional material cross-section with an electric-field overlay](assets/device-field-view.jpg)](assets/device-field-view.jpg)

*Device structure · Page 9, Figure 11. The central region labeled “sample” in the 2D input becomes air in the 3D version. This material change complicates a direct comparison.*

## What the curves establish

The current minima gave us a region to investigate. Choosing a sensing bias also requires the local current response to gate voltage, the readout method and the noise level. Our simulations did not establish an optimum for biological detection. Carrier mobility was an input to the model.

We saw little visible change in the temperature plots as we varied gate bias. The electrical input files do not preserve the thermal model or boundary conditions needed to reproduce that result. The [thermal figure and model notes](technical-notes.md#thermal-model) explain why the question remains open.

[Read the modeling assumptions, equations and literature →](technical-notes.md)

---

[← Vehicle radar and display](../TDPS_Radar_Display/README.md) · [All projects](../../README.md)
