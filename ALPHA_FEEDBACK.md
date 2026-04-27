# Alpha Tester Feedback

A running log of feedback from external alpha testers, with resolution status. Each batch is dated; original-language quotes are preserved alongside English translations.

---

## Batch 1 — 2026-04-27

### Items

| # | Translation (EN) | Original (IT) | Category | Status |
|---|---|---|---|---|
| 1 | No obvious place to find options/preferences. | Non c'è un posto ovvio dove trovare le opzioni/preferenze. | UX | **Fixed** |
| 2 | Font size adjustment for users with aging eyes / small screens. | Poter aggiustare la dimensione del font aiuta quelli di noi con occhi che invecchiano e schermi piccini. | UX | **Fixed** |
| 3 | First-run docking is empty; user must dock manually. Should ship a default layout. | La prima volta che lo apri devi fare il docking a mano. Meglio iniziare con una configurazione di default. | UX | **Fixed** |
| 4 | Toolbox tools have no tooltips on hover. | Cosa fanno i tool nella toolbox non è ovvio. Un tooltip che compare quando ci passi sopra con il mouse aiuterebbe. | UX | **Fixed** |
| 5 | Clicking on an object in the viewport does not select it. Outliner / box-select work. | Cliccare su un oggetto nella finestra non lo seleziona. Bisogna andare nell'outliner o selezionare un'area. | Bug | **Fixed** |
| 6 | Editing IOR or curvature of a lens does not update its focal length. | Cambiare indice di rifrazione o curvatura delle lenti non ne cambia la distanza focale. | Bug / Schema | **Fixed** |
| 7 | Apertures and mirrors expose a refractive index property — physically meaningless. | Gli oggetti di tipo "aperture" hanno un indice di rifrazione, che non ha molto senso. Stessa cosa per gli specchi. | Schema | **Fixed** |
| 8 | Beam splitter direction (which side is input) is not visible. | Non è ovvio per niente da che parte va la luce nei beam splitter. | UX | **Fixed** |
| 9 | Filters expose many properties only useful for ray-tracing — would prefer just color + transparency. | I filtri hanno anche loro un sacco di proprietà utili solo se vuoi fare il ray tracing automatico. Sarebbe probabilmente più utile dargli solo un colore e una trasparenza. | Schema | **Fixed** |
| 10 | Lenses have no obvious way to change color/transparency. | Le lenti, al contrario, non hanno un modo ovvio per cambiargli colore/trasparenza. | Schema | **Fixed** |
| 11 | Almost all the 3D models need to be redone. | Quasi tutti i modelli vanno rifatti, ma quello è il meno. | Assets | Deferred |
| 12 | Background change is not discoverable (the user knows it's possible but can't find it). | So che è possibile, ma non mi è ovvio come cambiare il background. | UX | **Fixed** |
| 13 | Switching from 2D Top view to 3D Ortho or 3D Perspective shows a blank viewport. | Se da 2D Top view vado a 3D ortho o 3D perspective, non vedo più niente sullo schermo. | Bug | **Fixed** |
| 14 | Alt+mouse-click does not move the camera (zoom, etc.). | Anche premendo Alt+mouse click non riesco a muovere la telecamera, zoomare ecc. | Bug | **Fixed** |

### Resolution notes (Batch 1)

Branch: `feature/alpha-feedback-fixes`.

- **#5 (B1) — viewport click-select.** In Select mode the click was deferred to mouse-release and could be silently dropped if the cursor briefly left the viewport rect. Now Select-mode does an immediate raycast on mouse-down (matching Move/Rotate/Scale and Maya/Blender convention); the box-select still works on actual drag. `src/main.cpp` Select-mode press handler.
- **#6 (B3/S4) — focal length / IOR / curvature decoupled.** `optics.focalLength` is now recomputed every frame from the lensmaker equation `1/f = (n−1)(1/R1 − 1/R2)` whenever the Properties panel is shown for a Lens. The standalone editable Focal Length field is gone; the default at element creation is also derived. `src/ui/properties_panel.cpp`, `src/elements/basic_elements.cpp`.
- **#7, #9, #10 (S1–S3) — per-type Properties panel.** The common `IOR` / `Reflectivity` / `Transmissivity` block in Optical Properties is now gated by element type. Apertures, mirrors, detectors etc. no longer show nonsense fields. Lens gained inline `Tint` (color) and `Transparency` (surfaced from the Material section). Filter gained `Transparency`. `src/ui/properties_panel.cpp`.
- **#13 (B2) — blank viewport on mode switch.** After every camera-mode change the viewport now auto-frames the visible scene contents (or resets the view if the scene is empty). `src/main.cpp` (`frameSceneOrReset` lambda used by all 4 mode-switch sites).
- **#14 (U7) — Alt+mouse for camera.** The camera-drag gate now accepts Ctrl OR Alt; tool-click gates correspondingly check the unified "no camera modifier" condition. `src/main.cpp`.

### Resolution notes (Batch 1, second pass)

- **#1, #2 (U1+U2) — Preferences panel + font scale.** New `PreferencesPanel` (`src/ui/preferences_panel.{h,cpp}`) with a global font-scale slider (`io.FontGlobalScale`), snap-defaults section, and a camera-modifier reference. Reachable from `Edit → Preferences…` (the conventional Windows location) and from `Window → Preferences`.
- **#3 (U3) — Default first-run docking layout.** On startup, if `imgui.ini` doesn't exist in the working directory, a curated default layout is written to disk before ImGui's auto-load runs. `src/main.cpp` (`kDefaultImguiIni`).
- **#4 (U4) — Toolbox tooltips.** Each tool button now shows a multi-line tooltip on hover (name, hotkey, one-line how-to). `src/ui/toolbox_panel.cpp`.
- **#8 (U5) — Beam-splitter input indicator.** New `generateBeamSplitterWireframe` adds the internal 45° diagonal (showing the reflective coating) and a small arrow on the input face, so users can see which side light enters from. `src/render/viewport.cpp`.
- **#12 (U6) — Background discoverability.** `View → Background` submenu now exposes mode (Solid/Gradient) plus the relevant color picker(s) inline, with a pointer to the Style Editor for full controls. `src/main.cpp` View menu.

### Open items in Batch 1

- **#11** — Asset rework. Tester themselves dismissed as low priority. Deferred.

All actionable items in Batch 1 are resolved.
