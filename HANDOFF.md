# HANDOFF – PROBLEM 10

## Stand (18.12.2026)
- Repo angelegt, Abläufe (build, automerge, auto-release, strip-standalone) auf `main`, VERSION 0.0.0 (Platzhalter).
- Basis für Code und GUI: F1VE (swtdr34mz-afk/FAKE5) – Take-5-Engine ist der nächste Verwandte.
- Referenz: Prophet-10 Rev4 User's Guide v1.0 (Okt. 2020), Panel-Foto top-down (musictech).

## Plan
- Engine: 2 VCOs (A: Saw/Pulse/PW/Sync; B: Saw/Tri/Pulse/PW/Fine/LO FREQ/KEYBD), Mixer A/B/Noise, 4-Pol-LP mit
  Umschalter REV 1/2 (SSM-Charakter) / REV 3 (CEM-Charakter, ändert auch die Hüllkurvenform), Keyboard Off/Half/Full,
  Filter-/Amp-ADSR, POLY MOD (Filt Env, Osc B → Freq A, PW A, Filter), LFO (Saw/Tri/Square, Initial Amount),
  WHEEL MOD (LFO↔Noise → Freq A/B, PW A/B, Filter), Glide (poly), Unison (Stimmenzahl, Detune, Chord Memory,
  Key Priority), VINTAGE 1–4, Velocity Filt/Amp, Aftertouch Filt/LFO, Release-Schalter, Bend-Range 1–12.
- VOICES 5 / 10; bei 10: SINGLE / LAYER / SPLIT (zwei Programme à 5 Stimmen, Split Standard C3).
- Klangreferenz: Jonathan C nimmt seinen Prophet-10 mit C0PYC4T auf.

## Nächster Schritt
- Look mit Tom festlegen (Vorschau), dann Arbeits-Branch `p10/first-version` von `main`.
