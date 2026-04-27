# OpticSketch - Optical Bench Diagram Editor

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

---

## Quick Start for Development

> **For Claude Code / AI Assistants**: This document contains complete specifications for implementing OpticSketch. Start with the **Implementation Guide** section for build setup, class specifications, and implementation order. Follow phases sequentially.

**What is this?** A lightweight desktop app for creating publication-quality optical bench diagrams.

**Tech Stack:** C++17, ImGui (Moonlight theme), OpenGL 3.3, GLFW, GLM

**Platforms:** Linux (primary target for university labs) + Windows (for researchers at home)

**UI Style:** Spartano ma professionale - dark Moonlight theme with blue accents, Inter font

**Key Features:**
- 3D viewport (ortho + perspective + 2D top-down)
- Drag & drop optical elements (14 types: lasers, mirrors, lenses, prisms, gratings, filters, apertures, etc.)
- Manual + simulated beam propagation (geometric ray tracing with thin-lens model, diffraction, filtering)
- Gaussian beam propagation (waist, divergence, Rayleigh range)
- Multiple visual styles (schematic, presentation, technical)
- Export to PNG, SVG, TikZ/LaTeX, PDF, animated GIF/MP4
- Snap-to-beam with auto-orient
- Template library (Michelson, Mach-Zehnder, Fabry-Perot, and more)
- Cross-platform project files (.optsk) - work seamlessly between Linux and Windows

**Start here:** Jump to [Implementation Guide](#implementation-guide-for-claude-code) for code specifications.

---

## Design Document v0.1

---

## Overview

**OpticSketch** is a lightweight, cross-platform desktop application for creating professional optical bench diagrams. Designed for physicists, researchers, and educators who need to produce publication-quality schematics of optical setups without the overhead of full 3D software.

### Target Users
- University researchers preparing papers and publications
- Physics professors creating lecture materials
- Lab technicians documenting experimental setups
- Students learning optical system design

### Core Philosophy
- **Simple**: Learn in minutes, not hours
- **Beautiful**: Output quality suitable for Nature, not just lab notebooks
- **Flexible**: User chooses the visual style that fits their needs

---

## Visual Styles

The application offers multiple rendering styles, selectable per-project or per-export:

### 1. Schematic (Publication)
Clean, vector-based style optimized for scientific papers.
- Monochrome or minimal color palette
- Standard optical symbols (ISO/DIN conventions)
- Hairline precision
- Optimized for print at any scale
- Computer Modern or similar serif labels

### 2. Presentation
Enhanced visual style for slides and posters.
- Laser beams with subtle glow/bloom effect
- Soft shadows beneath components
- Gradient fills on optical elements
- Metallic appearance on mirrors and mounts
- High contrast, vibrant wavelength colors

### 3. Technical
Engineering-focused style with measurements.
- Dimension lines and annotations
- Grid overlay with scale
- Component specifications visible
- BOM (Bill of Materials) generation
- Suitable for lab setup documentation

### 4. Custom (Advanced)
User-defined style parameters:
- Line weights
- Color schemes
- Glow intensity
- Shadow opacity
- Label fonts and sizes

---

## Optical Elements Library

The element library is the core of OpticSketch. It must be comprehensive, searchable, and extensible.

### Library Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                      ELEMENT LIBRARY                            │
├─────────────────────────────────────────────────────────────────┤
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐             │
│  │   BUILTIN   │  │    USER     │  │  COMMUNITY  │             │
│  │  (shipped)  │  │  (custom)   │  │  (online)   │             │
│  └─────────────┘  └─────────────┘  └─────────────┘             │
│         │                │                │                     │
│         └────────────────┼────────────────┘                     │
│                          ▼                                      │
│              ┌─────────────────────┐                            │
│              │   LIBRARY MANAGER   │                            │
│              │  (search, filter,   │                            │
│              │   categories, tags) │                            │
│              └─────────────────────┘                            │
│                          │                                      │
│         ┌────────────────┼────────────────┐                     │
│         ▼                ▼                ▼                     │
│   ┌──────────┐    ┌──────────┐    ┌──────────┐                 │
│   │ Palette  │    │ Search   │    │ Favorites│                 │
│   │ (drag)   │    │ Results  │    │ (quick)  │                 │
│   └──────────┘    └──────────┘    └──────────┘                 │
└─────────────────────────────────────────────────────────────────┘
```

### Library Sources

| Source | Location | Description |
|--------|----------|-------------|
| **Builtin** | `assets/library/builtin/` | Ships with application, read-only |
| **User** | `~/.opticsketch/library/` (Linux) or `%APPDATA%/OpticSketch/library/` (Windows) | User-created or imported elements |
| **Community** | Online repository (future) | Shared elements from other users |
| **Vendor** | Importable catalogs | Thorlabs, Newport, Edmund Optics style packs |

### Element Definition Format (.optelem)

Each element is defined by a JSON file with optional associated mesh files.

```
library/
├── builtin/
│   ├── sources/
│   │   ├── laser_generic.optelem
│   │   ├── laser_hene.optelem
│   │   ├── led_generic.optelem
│   │   └── fiber_output.optelem
│   ├── mirrors/
│   │   ├── mirror_flat.optelem
│   │   ├── mirror_curved_concave.optelem
│   │   ├── mirror_curved_convex.optelem
│   │   ├── mirror_dichroic.optelem
│   │   └── mirror_parabolic.optelem
│   ├── lenses/
│   │   └── ...
│   ├── beamsplitters/
│   │   └── ...
│   ├── detectors/
│   │   └── ...
│   ├── filters/
│   │   └── ...
│   ├── modulators/
│   │   └── ...
│   ├── apertures/
│   │   └── ...
│   ├── prisms/
│   │   └── ...
│   ├── gratings/
│   │   └── ...
│   ├── mounts/
│   │   └── ...
│   └── _categories.json
└── user/
    └── ...
```

### Element Schema (.optelem)

```json
{
  "$schema": "https://opticsketch.org/schemas/element-v1.json",
  "meta": {
    "id": "lens_planoconvex_25mm",
    "name": "Plano-Convex Lens 25mm",
    "description": "Standard plano-convex lens with 25mm focal length",
    "version": "1.0",
    "author": "OpticSketch",
    "license": "MIT",
    "tags": ["lens", "converging", "plano-convex", "singlet"],
    "category": "lenses",
    "subcategory": "spherical",
    "vendor": null,
    "part_number": null,
    "datasheet_url": null
  },
  
  "geometry": {
    "type": "procedural",
    "generator": "lens_planoconvex",
    "params": {
      "diameter": 25.4,
      "center_thickness": 5.0,
      "edge_thickness": 2.0,
      "radius_curved": 25.8
    },
    "bounds": {
      "width": 25.4,
      "height": 25.4,
      "depth": 5.0
    }
  },
  
  "physics": {
    "type": "lens",
    "focal_length": 25.0,
    "material": "N-BK7",
    "ior": 1.5168,
    "ior_dispersion": {
      "model": "sellmeier",
      "coefficients": [1.03961212, 0.231792344, 1.01046945, 0.00600069867, 0.0200179144, 103.560653]
    },
    "surfaces": [
      { "type": "flat", "side": "front" },
      { "type": "spherical", "side": "back", "radius": 25.8, "convex": true }
    ],
    "aperture": 25.4,
    "clear_aperture": 22.0,
    "coating": "uncoated"
  },
  
  "rendering": {
    "material": "glass",
    "color": [0.9, 0.95, 1.0, 0.3],
    "ior_visual": 1.5,
    
    "schematic": {
      "symbol": "lens_converging",
      "stroke_width": 1.5,
      "show_focal_points": true
    },
    
    "presentation": {
      "use_pbr": true,
      "roughness": 0.05,
      "transmission": 0.95
    }
  },
  
  "parameters": [
    {
      "id": "focal_length",
      "name": "Focal Length",
      "type": "float",
      "unit": "mm",
      "default": 25.0,
      "min": 5.0,
      "max": 1000.0,
      "affects": ["physics.focal_length", "geometry.params.radius_curved"]
    },
    {
      "id": "diameter", 
      "name": "Diameter",
      "type": "float",
      "unit": "mm",
      "default": 25.4,
      "min": 5.0,
      "max": 100.0,
      "affects": ["geometry.params.diameter", "physics.aperture"]
    },
    {
      "id": "coating",
      "name": "Coating",
      "type": "enum",
      "options": ["uncoated", "AR-VIS", "AR-NIR", "BBAR"],
      "default": "uncoated",
      "affects": ["physics.coating"]
    }
  ],
  
  "ports": [
    { "id": "input", "position": [0, 0, -2.5], "direction": [0, 0, -1], "type": "optical" },
    { "id": "output", "position": [0, 0, 2.5], "direction": [0, 0, 1], "type": "optical" }
  ],
  
  "labels": {
    "default": "f={focal_length}mm",
    "detailed": "{name}\nf={focal_length}mm\nØ{diameter}mm"
  },
  
  "thumbnail": "lens_planoconvex_25mm.png"
}
```

### Geometry Types

Elements can define geometry in multiple ways:

| Type | Description | Use Case |
|------|-------------|----------|
| `procedural` | Generated from parameters | Lenses, mirrors, simple shapes |
| `mesh` | External .obj or .glb file | Complex shapes, vendor models |
| `primitive` | Built-in primitives | Cylinders, boxes, spheres |
| `compound` | Multiple sub-geometries | Assemblies, mounts with optics |

#### Procedural Generators

```cpp
// Built-in procedural mesh generators
enum class GeometryGenerator {
    // Lenses
    LensPlanoConvex,
    LensPlanoConcave,
    LensBiConvex,
    LensBiConcave,
    LensMeniscus,
    LensCylindrical,
    LensAchromat,        // Doublet
    
    // Mirrors
    MirrorFlat,
    MirrorCurvedConcave,
    MirrorCurvedConvex,
    MirrorParabolic,
    MirrorElliptical,
    
    // Prisms
    PrismTriangular,
    PrismRightAngle,
    PrismPenta,
    PrismDove,
    PrismAnamorphic,
    
    // Beam splitters
    BeamSplitterCube,
    BeamSplitterPlate,
    
    // Apertures
    ApertureCircular,
    ApertureRectangular,
    ApertureSlit,
    ApertureIris,
    
    // Other
    Grating,
    Crystal,
    FiberTip,
    DetectorSurface,
    
    // Mounts
    MountPost,
    MountBase,
    MountClamp,
};
```

### Physics Types

| Type | Ray Behavior | Parameters |
|------|--------------|------------|
| `source` | Emits rays | wavelength, divergence, power, beam_profile |
| `mirror` | Reflects | reflectivity, surface_type |
| `lens` | Refracts | focal_length, material, ior |
| `beamsplitter` | Splits | ratio, polarization_dependent |
| `absorber` | Terminates | absorption |
| `detector` | Records | sensitivity, area |
| `aperture` | Clips | shape, size |
| `modulator` | Modifies | effect_type |
| `grating` | Diffracts | lines_per_mm, blaze_angle, orders |
| `crystal` | Nonlinear | crystal_type, phase_matching |

### Categories & Subcategories

```json
{
  "categories": [
    {
      "id": "sources",
      "name": "Light Sources",
      "icon": "icon_source.png",
      "subcategories": [
        { "id": "lasers", "name": "Lasers" },
        { "id": "leds", "name": "LEDs & Lamps" },
        { "id": "fiber_sources", "name": "Fiber-Coupled" }
      ]
    },
    {
      "id": "mirrors",
      "name": "Mirrors & Reflectors",
      "icon": "icon_mirror.png",
      "subcategories": [
        { "id": "flat", "name": "Flat Mirrors" },
        { "id": "curved", "name": "Curved Mirrors" },
        { "id": "dichroic", "name": "Dichroic Mirrors" },
        { "id": "special", "name": "Special (OAP, etc.)" }
      ]
    },
    {
      "id": "lenses",
      "name": "Lenses",
      "icon": "icon_lens.png", 
      "subcategories": [
        { "id": "spherical", "name": "Spherical" },
        { "id": "cylindrical", "name": "Cylindrical" },
        { "id": "aspheric", "name": "Aspheric" },
        { "id": "achromats", "name": "Achromats" },
        { "id": "objectives", "name": "Objectives" }
      ]
    },
    {
      "id": "beamsplitters",
      "name": "Beam Splitters",
      "icon": "icon_bs.png",
      "subcategories": [
        { "id": "plate", "name": "Plate BS" },
        { "id": "cube", "name": "Cube BS" },
        { "id": "polarizing", "name": "Polarizing BS" },
        { "id": "dichroic", "name": "Dichroic BS" }
      ]
    },
    {
      "id": "filters",
      "name": "Filters & Polarizers",
      "icon": "icon_filter.png",
      "subcategories": [
        { "id": "nd", "name": "Neutral Density" },
        { "id": "bandpass", "name": "Bandpass" },
        { "id": "longpass", "name": "Longpass/Shortpass" },
        { "id": "polarizers", "name": "Polarizers" },
        { "id": "waveplates", "name": "Waveplates" }
      ]
    },
    {
      "id": "apertures",
      "name": "Apertures & Slits",
      "icon": "icon_aperture.png",
      "subcategories": [
        { "id": "iris", "name": "Iris Diaphragms" },
        { "id": "pinhole", "name": "Pinholes" },
        { "id": "slit", "name": "Slits" }
      ]
    },
    {
      "id": "modulators",
      "name": "Modulators",
      "icon": "icon_modulator.png",
      "subcategories": [
        { "id": "aom", "name": "Acousto-Optic" },
        { "id": "eom", "name": "Electro-Optic" },
        { "id": "slm", "name": "Spatial Light Mod." },
        { "id": "mechanical", "name": "Choppers & Shutters" }
      ]
    },
    {
      "id": "dispersive",
      "name": "Dispersive Elements",
      "icon": "icon_prism.png",
      "subcategories": [
        { "id": "prisms", "name": "Prisms" },
        { "id": "gratings", "name": "Diffraction Gratings" },
        { "id": "crystals", "name": "Crystals" }
      ]
    },
    {
      "id": "detectors",
      "name": "Detectors",
      "icon": "icon_detector.png",
      "subcategories": [
        { "id": "photodiodes", "name": "Photodiodes" },
        { "id": "cameras", "name": "Cameras" },
        { "id": "spectrometers", "name": "Spectrometers" },
        { "id": "power_meters", "name": "Power Meters" }
      ]
    },
    {
      "id": "fiber",
      "name": "Fiber Optics",
      "icon": "icon_fiber.png",
      "subcategories": [
        { "id": "patch_cables", "name": "Patch Cables" },
        { "id": "collimators", "name": "Collimators" },
        { "id": "couplers", "name": "Couplers & Splitters" }
      ]
    },
    {
      "id": "mounts",
      "name": "Mounts & Mechanics",
      "icon": "icon_mount.png",
      "subcategories": [
        { "id": "posts", "name": "Posts & Bases" },
        { "id": "holders", "name": "Optic Holders" },
        { "id": "stages", "name": "Translation Stages" },
        { "id": "rails", "name": "Rails & Carriers" },
        { "id": "breadboards", "name": "Breadboards" }
      ]
    }
  ]
}
```

### Search & Filter System

The library panel supports powerful search:

```cpp
struct LibraryFilter {
    std::string searchText;           // Free text search
    std::vector<std::string> tags;    // Required tags (AND)
    std::string category;             // Category filter
    std::string subcategory;          // Subcategory filter
    
    // Parameter ranges
    std::optional<Range<float>> focalLength;
    std::optional<Range<float>> diameter;
    std::optional<Range<float>> wavelength;
    
    // Source filters
    bool showBuiltin = true;
    bool showUser = true;
    bool showCommunity = true;
    std::optional<std::string> vendor;
    
    // Sort
    enum class SortBy { Name, Category, RecentlyUsed, MostUsed };
    SortBy sortBy = SortBy::Name;
};

// Search examples:
// "lens f=50" -> lenses with focal_length=50
// "mirror curved" -> curved mirrors
// "thorlabs" -> elements from Thorlabs
// "bs 50:50" -> 50:50 beam splitters
// "#converging #coated" -> tagged elements
```

### Library Panel UI (Unreal/Unity Style Asset Browser)

The library panel follows the familiar asset browser paradigm from game engines:

```
┌─────────────────────────────────────────────────────────────────────────────┐
│ ELEMENT LIBRARY                                              [≡] [⊞] [☰]   │
├─────────────────────────────────────────────────────────────────────────────┤
│ ┌─────┬─────┬─────┬─────┬─────┬─────┬─────┬─────┬─────┬─────┬─────┬─────┐  │
│ │ ALL │LASER│MIRROR│LENS│ BS │FILTER│PRISM│APERT│DETECT│FIBER│MOUNT│CUSTOM│ │
│ └─────┴─────┴─────┴─────┴─────┴─────┴─────┴─────┴─────┴─────┴─────┴─────┘  │
├─────────────────────────────────────────────────────────────────────────────┤
│ 🔍 [Search...                                    ] [Thorlabs▼] [★ Favs]    │
├────────────────────────────────────────────────────┬────────────────────────┤
│                                                    │                        │
│  ┌────────┐ ┌────────┐ ┌────────┐ ┌────────┐      │    PREVIEW             │
│  │ ┌────┐ │ │ ┌────┐ │ │ ┌────┐ │ │ ┌────┐ │      │   ┌──────────────┐    │
│  │ │ 🔴 │ │ │ │ 🔴 │ │ │ │ 🔴 │ │ │ │💡│ │      │   │              │    │
│  │ │    │ │ │ │════│ │ │ └────┘ │ │ │    │ │      │   │    ┌────┐    │    │
│  │ └────┘ │ │ └────┘ │ │        │ │ └────┘ │      │   │   /      \   │    │
│  │ HeNe   │ │ Diode  │ │ Fiber  │ │  LED   │      │   │  (        )  │    │
│  │ Laser  │ │ Laser  │ │ Output │ │ Source │      │   │   \______/   │    │
│  │ ★      │ │        │ │        │ │        │      │   │              │    │
│  └────────┘ └────────┘ └────────┘ └────────┘      │   └──────────────┘    │
│                                                    │                        │
│  ┌────────┐ ┌────────┐ ┌────────┐ ┌────────┐      │  Plano-Convex Lens     │
│  │ ┌────┐ │ │ ┌────┐ │ │ ┌────┐ │ │ ┌────┐ │      │  f = 50mm              │
│  │ │)  (│ │ │ │(  )│ │ │ │)(  │ │ │ │(||)│ │      │  Ø 25.4mm              │
│  │ └────┘ │ │ └────┘ │ │ └────┘ │ │ └────┘ │      │  N-BK7                 │
│  │ Plano  │ │ Bi-    │ │ Plano  │ │Achro-  │      │  ─────────────────     │
│  │ Convex │ │ Convex │ │Concave │ │ mat    │      │  Vendor: Generic       │
│  │    ★   │ │        │ │        │ │        │      │  Part#: PCX-25-50      │
│  └────────┘ └────────┘ └────────┘ └────────┘      │                        │
│                                                    │  [Add to Favorites]    │
│  ─────────── Thorlabs ───────────                 │  [Open Datasheet]      │
│                                                    │                        │
│  ┌────────┐ ┌────────┐ ┌────────┐ ┌────────┐      │  PARAMETERS            │
│  │ ┌────┐ │ │ ┌────┐ │ │ ┌────┐ │ │ ┌────┐ │      │  Focal Length: 50mm    │
│  │ │)  (│ │ │ │)  (│ │ │ │)  (│ │ │ │)  (│ │      │  Diameter: 25.4mm      │
│  │ └────┘ │ │ └────┘ │ │ └────┘ │ │ └────┘ │      │  Coating: Uncoated     │
│  │LA1050-A│ │LA1131-A│ │LA1255-A│ │LA1433-A│      │                        │
│  │ f=100  │ │ f=50   │ │ f=75   │ │ f=150  │      │                        │
│  └────────┘ └────────┘ └────────┘ └────────┘      │                        │
│                                                    │                        │
├────────────────────────────────────────────────────┴────────────────────────┤
│  Showing 24 of 156 elements                          Grid Size: [====●===] │
└─────────────────────────────────────────────────────────────────────────────┘
```

#### UI Features

| Feature | Description |
|---------|-------------|
| **Category Tabs** | Quick filter by element type (Laser, Mirror, Lens, etc.) |
| **Search Bar** | Free text search with autocomplete |
| **Vendor Filter** | Dropdown to filter by manufacturer (All, Thorlabs, Newport, Edmund, Generic) |
| **Favorites Toggle** | Show only starred elements |
| **Grid/List View** | Toggle between thumbnail grid and detailed list |
| **Preview Panel** | 3D preview of selected element with rotation |
| **Info Panel** | Specifications, vendor info, datasheet link |
| **Grid Size Slider** | Adjust thumbnail size |
| **Drag to Viewport** | Drag any element directly onto the canvas |
| **Right-click Menu** | Add to favorites, duplicate, edit (user elements), delete (user only) |

#### Tab Categories

```cpp
enum class LibraryTab {
    All,        // Show everything
    Sources,    // LASER tab - Lasers, LEDs, fiber outputs
    Mirrors,    // MIRROR tab - All reflective elements
    Lenses,     // LENS tab - All refractive elements
    Splitters,  // BS tab - Beam splitters, combiners
    Filters,    // FILTER tab - ND, bandpass, polarizers, waveplates
    Prisms,     // PRISM tab - Prisms, gratings, crystals
    Apertures,  // APERT tab - Iris, pinhole, slits
    Detectors,  // DETECT tab - Cameras, photodiodes, power meters
    Fiber,      // FIBER tab - Fibers, collimators, couplers
    Mounts,     // MOUNT tab - Posts, holders, stages, breadboards
    Custom,     // CUSTOM tab - User-created elements only
};
```

### Custom Element Creator

Users can create custom elements through a wizard:

```
┌─────────────────────────────────────────────────────────────┐
│              CREATE CUSTOM ELEMENT                    [X]   │
├─────────────────────────────────────────────────────────────┤
│ Step 2 of 4: Geometry                               ●●○○   │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  Geometry Type:                                             │
│  ○ Procedural (generate from parameters)                    │
│  ● Import Mesh (OBJ, GLB, STL)                             │
│  ○ Primitive (cylinder, box, sphere)                        │
│                                                             │
│  ┌───────────────────────────────────────────────────────┐ │
│  │                                                       │ │
│  │              [Drop mesh file here]                    │ │
│  │                  or click to browse                   │ │
│  │                                                       │ │
│  │  Supported: .obj, .glb, .gltf, .stl                  │ │
│  │                                                       │ │
│  └───────────────────────────────────────────────────────┘ │
│                                                             │
│  Mesh: custom_lens.obj ✓                                   │
│                                                             │
│  Scale: [1.0    ] mm    □ Flip normals                     │
│                                                             │
│  ┌────────────────────────┐                                │
│  │      ◆ Preview ◆       │ Vertices: 1,248                │
│  │         ____           │ Triangles: 2,492               │
│  │        /    \          │ Bounds: 25.4 x 25.4 x 8.2 mm   │
│  │       (      )         │                                │
│  │        \____/          │                                │
│  └────────────────────────┘                                │
│                                                             │
├─────────────────────────────────────────────────────────────┤
│                        [< Back]  [Next: Physics >]          │
└─────────────────────────────────────────────────────────────┘
```

### Vendor Import (Future Feature)

Import elements from vendor catalogs:

```cpp
// Supported vendor formats
enum class VendorFormat {
    Thorlabs,       // XML product catalog
    Newport,        // Product database
    EdmundOptics,   // CSV export
    Zemax,          // .zmx lens files
    OSLO,           // Lens prescription files
    Generic         // User-defined mapping
};

// Import dialog
struct VendorImportSettings {
    VendorFormat format;
    std::string catalogPath;
    std::vector<std::string> selectedProducts;
    bool importMeshes;       // If vendor provides 3D models
    bool importDatasheets;   // Link to PDFs
    std::string targetFolder; // User library subfolder
};
```

### Element Thumbnails

Thumbnails are auto-generated or provided:

```cpp
// Auto-generate thumbnail when element is created/modified
void generateThumbnail(const Element& element, const std::string& outputPath) {
    // 1. Create offscreen framebuffer (256x256)
    // 2. Setup orthographic camera fitting element bounds
    // 3. Render element with presentation style
    // 4. Add subtle shadow
    // 5. Save as PNG with transparency
}
```

### Builtin Library - Minimum Viable Set

Phase 1 must include at least these elements:

| Category | Elements |
|----------|----------|
| Sources | HeNe Laser (633nm), Generic Laser, LED, Fiber Output |
| Mirrors | Flat Mirror (1", 2"), Concave Mirror, Convex Mirror |
| Lenses | Plano-Convex (25, 50, 100mm), Plano-Concave, Bi-Convex, Achromat |
| Beam Splitters | 50:50 Cube, 50:50 Plate, PBS Cube |
| Filters | ND Filter (OD 0.5-3.0), Linear Polarizer, λ/2 Waveplate, λ/4 Waveplate |
| Apertures | Iris, Pinhole (10, 25, 50, 100µm), Single Slit |
| Prisms | Right-Angle Prism, Equilateral Prism |
| Detectors | Photodiode, Camera/Screen, Power Meter |
| Mounts | Post (various heights), Post Holder, Lens Mount, Mirror Mount |
| Other | Optical Table Grid, Breadboard |

### Example .optelem Files

#### HeNe Laser (laser_hene.optelem)
```json
{
  "meta": {
    "id": "laser_hene",
    "name": "HeNe Laser",
    "description": "Helium-Neon laser, 633nm red output",
    "version": "1.0",
    "author": "OpticSketch",
    "license": "MIT",
    "tags": ["laser", "source", "hene", "633nm", "red", "gas"],
    "category": "sources",
    "subcategory": "lasers"
  },
  "geometry": {
    "type": "procedural",
    "generator": "cylinder_with_cap",
    "params": {
      "length": 150.0,
      "diameter": 40.0,
      "output_diameter": 5.0
    }
  },
  "physics": {
    "type": "source",
    "wavelength": 632.8,
    "beam_diameter": 0.8,
    "divergence_mrad": 1.0,
    "polarization": "random",
    "coherence_length_mm": 300
  },
  "rendering": {
    "material": "metal",
    "color": [0.3, 0.3, 0.35, 1.0],
    "schematic": {
      "symbol": "laser_tube",
      "beam_color": [1.0, 0.0, 0.0]
    }
  },
  "parameters": [
    {
      "id": "power_mw",
      "name": "Power",
      "type": "float",
      "unit": "mW",
      "default": 5.0,
      "min": 0.5,
      "max": 50.0
    }
  ],
  "ports": [
    { "id": "output", "position": [75, 0, 0], "direction": [1, 0, 0], "type": "optical" }
  ],
  "labels": {
    "default": "HeNe",
    "detailed": "HeNe Laser\nλ={wavelength}nm\n{power_mw}mW"
  }
}
```

#### Flat Mirror 1" (mirror_flat_1inch.optelem)
```json
{
  "meta": {
    "id": "mirror_flat_1inch",
    "name": "Flat Mirror 1\"",
    "description": "1 inch diameter flat mirror, protected silver coating",
    "version": "1.0",
    "author": "OpticSketch",
    "license": "MIT",
    "tags": ["mirror", "flat", "1inch", "silver"],
    "category": "mirrors",
    "subcategory": "flat"
  },
  "geometry": {
    "type": "procedural",
    "generator": "mirror_flat",
    "params": {
      "diameter": 25.4,
      "thickness": 6.0
    }
  },
  "physics": {
    "type": "mirror",
    "reflectivity": 0.97,
    "surface": "flat",
    "coating": "protected_silver",
    "wavelength_range": [400, 2000]
  },
  "rendering": {
    "material": "metal",
    "color": [0.85, 0.88, 0.9, 1.0],
    "metallic": 1.0,
    "roughness": 0.05,
    "schematic": {
      "symbol": "mirror_flat",
      "stroke_width": 2.0,
      "hatch_back": true
    }
  },
  "parameters": [
    {
      "id": "angle",
      "name": "Angle",
      "type": "float",
      "unit": "°",
      "default": 45.0,
      "min": 0,
      "max": 90,
      "affects": ["transform.rotation"]
    }
  ],
  "ports": [
    { "id": "input", "position": [0, 0, 3], "direction": [0, 0, 1], "type": "optical" },
    { "id": "output", "position": [0, 0, 3], "direction": [0, 0, 1], "type": "optical", "computed": true }
  ],
  "labels": {
    "default": "M",
    "detailed": "Mirror 1\"\n{coating}"
  }
}
```

#### Plano-Convex Lens 50mm (lens_planoconvex_50mm.optelem)
```json
{
  "meta": {
    "id": "lens_planoconvex_50mm",
    "name": "Plano-Convex Lens f=50mm",
    "description": "N-BK7 plano-convex lens, 25.4mm diameter, 50mm focal length",
    "version": "1.0",
    "author": "OpticSketch",
    "license": "MIT",
    "tags": ["lens", "plano-convex", "converging", "50mm", "bk7"],
    "category": "lenses",
    "subcategory": "spherical"
  },
  "geometry": {
    "type": "procedural",
    "generator": "lens_planoconvex",
    "params": {
      "diameter": 25.4,
      "center_thickness": 6.2,
      "edge_thickness": 2.5,
      "radius_curved": 25.8
    }
  },
  "physics": {
    "type": "lens",
    "focal_length": 50.0,
    "material": "N-BK7",
    "ior": 1.5168,
    "surfaces": [
      { "type": "flat", "side": "front" },
      { "type": "spherical", "side": "back", "radius": 25.8, "convex": true }
    ],
    "aperture": 25.4,
    "coating": "uncoated"
  },
  "rendering": {
    "material": "glass",
    "color": [0.92, 0.95, 1.0, 0.35],
    "ior_visual": 1.5,
    "schematic": {
      "symbol": "lens_converging",
      "stroke_width": 1.5,
      "show_focal_points": true
    }
  },
  "parameters": [
    {
      "id": "focal_length",
      "name": "Focal Length",
      "type": "float",
      "unit": "mm",
      "default": 50.0,
      "min": 10.0,
      "max": 500.0,
      "affects": ["physics.focal_length"]
    }
  ],
  "ports": [
    { "id": "input", "position": [0, 0, -3.1], "direction": [0, 0, -1], "type": "optical" },
    { "id": "output", "position": [0, 0, 3.1], "direction": [0, 0, 1], "type": "optical" },
    { "id": "focal_point", "position": [0, 0, 50], "direction": [0, 0, 1], "type": "reference", "computed": true }
  ],
  "labels": {
    "default": "f=50",
    "detailed": "PCX Lens\nf={focal_length}mm\nØ25.4mm"
  }
}
```

#### 50:50 Beam Splitter Cube (beamsplitter_cube_5050.optelem)
```json
{
  "meta": {
    "id": "beamsplitter_cube_5050",
    "name": "50:50 Beam Splitter Cube",
    "description": "Non-polarizing beam splitter cube, 50:50 split ratio",
    "version": "1.0",
    "author": "OpticSketch",
    "license": "MIT",
    "tags": ["beamsplitter", "cube", "5050", "non-polarizing"],
    "category": "beamsplitters",
    "subcategory": "cube"
  },
  "geometry": {
    "type": "procedural",
    "generator": "beamsplitter_cube",
    "params": {
      "size": 25.4
    }
  },
  "physics": {
    "type": "beamsplitter",
    "split_ratio": 0.5,
    "polarization_dependent": false,
    "coating": "dielectric",
    "wavelength_range": [400, 700]
  },
  "rendering": {
    "material": "glass",
    "color": [0.9, 0.92, 0.95, 0.4],
    "show_diagonal": true,
    "diagonal_color": [0.7, 0.75, 0.8, 0.6],
    "schematic": {
      "symbol": "beamsplitter_cube",
      "stroke_width": 1.5,
      "show_diagonal": true
    }
  },
  "parameters": [
    {
      "id": "split_ratio",
      "name": "T:R Ratio",
      "type": "enum",
      "options": ["50:50", "70:30", "90:10"],
      "default": "50:50",
      "affects": ["physics.split_ratio"]
    }
  ],
  "ports": [
    { "id": "input", "position": [-12.7, 0, 0], "direction": [-1, 0, 0], "type": "optical" },
    { "id": "transmitted", "position": [12.7, 0, 0], "direction": [1, 0, 0], "type": "optical" },
    { "id": "reflected", "position": [0, 12.7, 0], "direction": [0, 1, 0], "type": "optical" }
  ],
  "labels": {
    "default": "BS",
    "detailed": "BS Cube\n{split_ratio}"
  }
}
```

---

## User Interface

### Design Philosophy

**Spartano ma professionale** - Physicists don't need flashy UIs, they need tools that work. The interface should be:
- Clean, dark, non-distracting
- High information density
- Keyboard-friendly
- Zero visual clutter
- Professional enough for screenshots in papers

### Visual Style Summary

```
┌─────────────────────────────────────────────────────────────────────────────┐
│ OPTICSKETCH                                        [_][□][X] │  ← Dark title bar
├─────────────────────────────────────────────────────────────────────────────┤
│ File  Edit  View  Elements  Style  Export  Help                              │  ← Subtle menu bar
├──────────────────┬────────────────────────────────────┬─────────────────────┤
│                  │                                    │                     │
│  ELEMENT LIBRARY │         3D VIEWPORT                │   PROPERTIES        │
│  ┌────────────┐  │                                    │                     │
│  │ Dark blue- │  │     Deep dark grey               │   Dark panels       │
│  │ grey panels│  │     background                     │   with subtle       │
│  │            │  │                                    │   borders           │
│  │ Blue accent│  │     Grid lines in                 │                     │
│  │ on hover   │  │     subtle grey                    │   Blue accent       │
│  │            │  │                                    │   on active         │
│  │ Gold star  │  │     Elements rendered             │   inputs            │
│  │ for favs   │  │     in full color                  │                     │
│  └────────────┘  │                                    │                     │
│                  │     Beams with glow                │                     │
│                  │                                    │                     │
├──────────────────┴────────────────────────────────────┴─────────────────────┤
│ Ready | Zoom: 100% | Grid: 25mm | Style: Presentation     │ Minimal status  │
└─────────────────────────────────────────────────────────────────────────────┘

Colors:
- Background:     #14161A (very dark blue-grey)
- Panels:         #171B22 (slightly lighter)
- Borders:        #333844 (subtle)
- Text:           #F2F2F2 (off-white, easy on eyes)
- Accent:         #6699E6 (calm blue, not aggressive)
- Accent Hover:   #80B3FF (brighter blue)
- Favorites:      #FFC832 (gold star)
```

### Theme: Moonlight (Modified)

We use the [Moonlight theme](https://github.com/Madam-Herta/Moonlight) as a base, with modifications for a more professional/scientific look.

```cpp
// src/ui/theme.h
#pragma once
#include <imgui.h>

namespace opticsketch {

void SetupMoonlightTheme() {
    // Moonlight style by deathsu/madam-herta (modified for OpticSketch)
    // Original: https://github.com/Madam-Herta/Moonlight
    
    ImGuiStyle& style = ImGui::GetStyle();
    
    // === GEOMETRY (slightly tighter for professional look) ===
    style.Alpha = 1.0f;
    style.DisabledAlpha = 0.6f;
    style.WindowPadding = ImVec2(10.0f, 10.0f);
    style.WindowRounding = 6.0f;           // Less round = more professional
    style.WindowBorderSize = 1.0f;
    style.WindowMinSize = ImVec2(200.0f, 100.0f);
    style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
    style.WindowMenuButtonPosition = ImGuiDir_Right;
    style.ChildRounding = 4.0f;
    style.ChildBorderSize = 1.0f;
    style.PopupRounding = 4.0f;
    style.PopupBorderSize = 1.0f;
    style.FramePadding = ImVec2(8.0f, 4.0f);
    style.FrameRounding = 4.0f;            // Subtle rounding
    style.FrameBorderSize = 0.0f;
    style.ItemSpacing = ImVec2(8.0f, 4.0f);
    style.ItemInnerSpacing = ImVec2(4.0f, 4.0f);
    style.CellPadding = ImVec2(8.0f, 4.0f);
    style.IndentSpacing = 20.0f;
    style.ColumnsMinSpacing = 6.0f;
    style.ScrollbarSize = 12.0f;
    style.ScrollbarRounding = 4.0f;
    style.GrabMinSize = 8.0f;
    style.GrabRounding = 4.0f;
    style.TabRounding = 4.0f;
    style.TabBorderSize = 0.0f;
    style.TabMinWidthForCloseButton = 0.0f;
    style.ColorButtonPosition = ImGuiDir_Right;
    style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
    style.SelectableTextAlign = ImVec2(0.0f, 0.0f);
    
    // === COLORS (Moonlight base with subtle accent adjustments) ===
    ImVec4* colors = style.Colors;
    
    // Backgrounds - deep blue-grey
    colors[ImGuiCol_WindowBg]             = ImVec4(0.078f, 0.086f, 0.102f, 1.0f);
    colors[ImGuiCol_ChildBg]              = ImVec4(0.092f, 0.100f, 0.116f, 1.0f);
    colors[ImGuiCol_PopupBg]              = ImVec4(0.078f, 0.086f, 0.102f, 0.98f);
    
    // Text
    colors[ImGuiCol_Text]                 = ImVec4(0.95f, 0.95f, 0.95f, 1.0f);
    colors[ImGuiCol_TextDisabled]         = ImVec4(0.50f, 0.50f, 0.55f, 1.0f);
    
    // Borders
    colors[ImGuiCol_Border]               = ImVec4(0.20f, 0.22f, 0.27f, 1.0f);
    colors[ImGuiCol_BorderShadow]         = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
    
    // Frame backgrounds
    colors[ImGuiCol_FrameBg]              = ImVec4(0.112f, 0.126f, 0.154f, 1.0f);
    colors[ImGuiCol_FrameBgHovered]       = ImVec4(0.157f, 0.169f, 0.192f, 1.0f);
    colors[ImGuiCol_FrameBgActive]        = ImVec4(0.157f, 0.169f, 0.192f, 1.0f);
    
    // Title bar
    colors[ImGuiCol_TitleBg]              = ImVec4(0.047f, 0.055f, 0.071f, 1.0f);
    colors[ImGuiCol_TitleBgActive]        = ImVec4(0.047f, 0.055f, 0.071f, 1.0f);
    colors[ImGuiCol_TitleBgCollapsed]     = ImVec4(0.078f, 0.086f, 0.102f, 1.0f);
    colors[ImGuiCol_MenuBarBg]            = ImVec4(0.098f, 0.106f, 0.122f, 1.0f);
    
    // Scrollbar
    colors[ImGuiCol_ScrollbarBg]          = ImVec4(0.047f, 0.055f, 0.071f, 1.0f);
    colors[ImGuiCol_ScrollbarGrab]        = ImVec4(0.118f, 0.133f, 0.149f, 1.0f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.157f, 0.169f, 0.192f, 1.0f);
    colors[ImGuiCol_ScrollbarGrabActive]  = ImVec4(0.200f, 0.220f, 0.270f, 1.0f);
    
    // Accent color: Soft scientific blue (not aggressive yellow)
    // Changed from Moonlight's yellow to a calm blue for professional look
    const ImVec4 accent       = ImVec4(0.40f, 0.60f, 0.90f, 1.0f);  // Soft blue
    const ImVec4 accentHover  = ImVec4(0.50f, 0.70f, 1.00f, 1.0f);
    const ImVec4 accentActive = ImVec4(0.35f, 0.55f, 0.85f, 1.0f);
    
    // Interactive elements with accent
    colors[ImGuiCol_CheckMark]            = accent;
    colors[ImGuiCol_SliderGrab]           = accent;
    colors[ImGuiCol_SliderGrabActive]     = accentHover;
    
    // Buttons
    colors[ImGuiCol_Button]               = ImVec4(0.118f, 0.133f, 0.149f, 1.0f);
    colors[ImGuiCol_ButtonHovered]        = ImVec4(0.182f, 0.190f, 0.197f, 1.0f);
    colors[ImGuiCol_ButtonActive]         = ImVec4(0.155f, 0.155f, 0.155f, 1.0f);
    
    // Headers (used in collapsing headers, tree nodes)
    colors[ImGuiCol_Header]               = ImVec4(0.141f, 0.163f, 0.206f, 1.0f);
    colors[ImGuiCol_HeaderHovered]        = ImVec4(0.180f, 0.200f, 0.250f, 1.0f);
    colors[ImGuiCol_HeaderActive]         = ImVec4(0.200f, 0.220f, 0.280f, 1.0f);
    
    // Separator
    colors[ImGuiCol_Separator]            = ImVec4(0.20f, 0.22f, 0.27f, 1.0f);
    colors[ImGuiCol_SeparatorHovered]     = accent;
    colors[ImGuiCol_SeparatorActive]      = accent;
    
    // Resize grip
    colors[ImGuiCol_ResizeGrip]           = ImVec4(0.15f, 0.15f, 0.15f, 1.0f);
    colors[ImGuiCol_ResizeGripHovered]    = accent;
    colors[ImGuiCol_ResizeGripActive]     = accentHover;
    
    // Tabs
    colors[ImGuiCol_Tab]                  = ImVec4(0.078f, 0.086f, 0.102f, 1.0f);
    colors[ImGuiCol_TabHovered]           = ImVec4(0.180f, 0.200f, 0.250f, 1.0f);
    colors[ImGuiCol_TabActive]            = ImVec4(0.141f, 0.163f, 0.206f, 1.0f);
    colors[ImGuiCol_TabUnfocused]         = ImVec4(0.078f, 0.086f, 0.102f, 1.0f);
    colors[ImGuiCol_TabUnfocusedActive]   = ImVec4(0.125f, 0.180f, 0.280f, 1.0f);
    
    // Docking
    colors[ImGuiCol_DockingPreview]       = accent;
    colors[ImGuiCol_DockingEmptyBg]       = ImVec4(0.05f, 0.05f, 0.05f, 1.0f);
    
    // Plot
    colors[ImGuiCol_PlotLines]            = ImVec4(0.52f, 0.60f, 0.70f, 1.0f);
    colors[ImGuiCol_PlotLinesHovered]     = accent;
    colors[ImGuiCol_PlotHistogram]        = accent;
    colors[ImGuiCol_PlotHistogramHovered] = accentHover;
    
    // Tables
    colors[ImGuiCol_TableHeaderBg]        = ImVec4(0.047f, 0.055f, 0.071f, 1.0f);
    colors[ImGuiCol_TableBorderStrong]    = ImVec4(0.20f, 0.22f, 0.27f, 1.0f);
    colors[ImGuiCol_TableBorderLight]     = ImVec4(0.15f, 0.17f, 0.20f, 1.0f);
    colors[ImGuiCol_TableRowBg]           = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
    colors[ImGuiCol_TableRowBgAlt]        = ImVec4(0.10f, 0.11f, 0.12f, 0.5f);
    
    // Selection & interaction
    colors[ImGuiCol_TextSelectedBg]       = ImVec4(0.30f, 0.45f, 0.70f, 0.5f);
    colors[ImGuiCol_DragDropTarget]       = accent;
    colors[ImGuiCol_NavHighlight]         = accent;
    colors[ImGuiCol_NavWindowingHighlight]= accent;
    colors[ImGuiCol_NavWindowingDimBg]    = ImVec4(0.10f, 0.10f, 0.20f, 0.5f);
    colors[ImGuiCol_ModalWindowDimBg]     = ImVec4(0.10f, 0.10f, 0.20f, 0.5f);
}

// Color constants for custom elements (beams, elements, etc.)
namespace Colors {
    // Laser beam colors (user can override)
    constexpr ImU32 BEAM_RED    = IM_COL32(255, 60, 60, 255);
    constexpr ImU32 BEAM_GREEN  = IM_COL32(60, 255, 60, 255);
    constexpr ImU32 BEAM_BLUE   = IM_COL32(60, 100, 255, 255);
    
    // Element category colors (for library panel icons)
    constexpr ImU32 CAT_SOURCES    = IM_COL32(255, 100, 100, 255);  // Red
    constexpr ImU32 CAT_MIRRORS    = IM_COL32(180, 180, 200, 255);  // Silver
    constexpr ImU32 CAT_LENSES     = IM_COL32(100, 180, 255, 255);  // Light blue
    constexpr ImU32 CAT_SPLITTERS  = IM_COL32(150, 200, 150, 255);  // Light green
    constexpr ImU32 CAT_FILTERS    = IM_COL32(200, 150, 255, 255);  // Purple
    constexpr ImU32 CAT_PRISMS     = IM_COL32(255, 200, 100, 255);  // Orange
    constexpr ImU32 CAT_APERTURES  = IM_COL32(150, 150, 150, 255);  // Grey
    constexpr ImU32 CAT_DETECTORS  = IM_COL32(100, 200, 200, 255);  // Cyan
    constexpr ImU32 CAT_FIBER      = IM_COL32(255, 200, 150, 255);  // Peach
    constexpr ImU32 CAT_MOUNTS     = IM_COL32(120, 120, 130, 255);  // Dark grey
    
    // UI accents
    constexpr ImU32 ACCENT         = IM_COL32(102, 153, 230, 255);  // Blue
    constexpr ImU32 FAVORITE_STAR  = IM_COL32(255, 200, 50, 255);   // Gold
    constexpr ImU32 SUCCESS        = IM_COL32(100, 200, 100, 255);  // Green
    constexpr ImU32 WARNING        = IM_COL32(255, 180, 50, 255);   // Orange
    constexpr ImU32 ERROR          = IM_COL32(255, 80, 80, 255);    // Red
}

} // namespace opticsketch
```

### Font Selection

For a scientific/professional look, we use:

```cpp
// In application initialization
void SetupFonts() {
    ImGuiIO& io = ImGui::GetIO();
    
    // Primary font: Inter or Roboto (clean, readable)
    // - Inter: https://rsms.me/inter/
    // - Or use system fonts
    float fontSize = 15.0f;
    
    // Try to load Inter, fallback to default
    ImFont* mainFont = io.Fonts->AddFontFromFileTTF(
        "assets/fonts/Inter-Regular.ttf", fontSize);
    
    if (!mainFont) {
        // Fallback: use ImGui's default with slightly better config
        ImFontConfig config;
        config.OversampleH = 2;
        config.OversampleV = 2;
        io.Fonts->AddFontDefault(&config);
    }
    
    // Monospace font for values, code, part numbers
    // - JetBrains Mono or Source Code Pro
    io.Fonts->AddFontFromFileTTF(
        "assets/fonts/JetBrainsMono-Regular.ttf", 14.0f);
    
    // Icon font (FontAwesome or similar) - optional
    // Merge with main font for inline icons
    ImFontConfig iconConfig;
    iconConfig.MergeMode = true;
    iconConfig.GlyphMinAdvanceX = fontSize;
    static const ImWchar iconRanges[] = { 0xf000, 0xf999, 0 };
    io.Fonts->AddFontFromFileTTF(
        "assets/fonts/fontawesome-webfont.ttf", fontSize, &iconConfig, iconRanges);
}
```

### Recommended Fonts (Free)

| Font | Use | License | Download |
|------|-----|---------|----------|
| **Inter** | UI text | OFL | rsms.me/inter |
| **Roboto** | Alternative UI | Apache 2.0 | Google Fonts |
| **JetBrains Mono** | Monospace values | OFL | jetbrains.com/lp/mono |
| **Source Code Pro** | Alternative mono | OFL | Adobe Fonts |
| **Font Awesome** | Icons | OFL/CC | fontawesome.com |

```
┌─────────────────────────────────────────────────────────────────────────┐
│  File   Edit   View   Elements   Style   Export   Help                  │
├─────────────┬───────────────────────────────────────────┬───────────────┤
│             │                                           │               │
│  LIBRARY    │                                           │  PROPERTIES   │
│             │                                           │               │
│ ┌─────────┐ │                                           │  Element:     │
│ │ Sources │ │                                           │  [Laser]      │
│ └─────────┘ │                                           │               │
│ ┌─────────┐ │              VIEWPORT                     │  Wavelength:  │
│ │ Mirrors │ │                                           │  [633] nm     │
│ └─────────┘ │         (Optical Bench Canvas)            │               │
│ ┌─────────┐ │                                           │  Label:       │
│ │ Lenses  │ │                                           │  [HeNe]       │
│ └─────────┘ │                                           │               │
│ ┌─────────┐ │                                           │  Rotation:    │
│ │ Filters │ │                                           │  [0.0] °      │
│ └─────────┘ │                                           │               │
│ ┌─────────┐ │                                           │  ─────────    │
│ │Detectors│ │                                           │               │
│ └─────────┘ │                                           │  [ ] Show     │
│             │                                           │      mount    │
│ ┌─────────┐ │                                           │               │
│ │ Search  │ │                                           │  [ ] Lock     │
│ │ [     ] │ │                                           │               │
│ └─────────┘ │                                           │               │
├─────────────┴───────────────────────────────────────────┴───────────────┤
│  Status: Ready  |  Zoom: 100%  |  Grid: 10mm  |  Style: Presentation    │
└─────────────────────────────────────────────────────────────────────────┘
```

### Main Viewport
- **Camera Modes**: 
  - 2D Top-down (classic optical bench view)
  - 3D Orthographic (isometric-style)
  - 3D Perspective (realistic depth)
- Pan: Middle mouse drag or Space + Left drag
- Zoom: Scroll wheel or Ctrl +/-
- **3D Orbit**: Alt + Left drag (perspective/ortho modes)
- **3D Reset View**: Home key or View menu presets
- Select: Left click
- Multi-select: Shift + Left click or drag box
- Rotate: R + mouse move or scroll on selected element
- Delete: Delete key or Backspace
- Duplicate: Ctrl+D or Alt+drag
- **Snap to optical axis**: Hold Ctrl while dragging

### Element Library Panel
- Collapsible categories
- Search/filter box
- Drag elements onto viewport
- Recent elements section
- Custom/saved elements

### Properties Panel
- Context-sensitive (shows selected element's parameters)
- Real-time preview of changes
- Preset values dropdown (common focal lengths, wavelengths, etc.)
- Lock element toggle
- Layer assignment

### Toolbar (Quick Access)
- Selection tool
- Move tool
- Rotate tool
- Beam draw tool (manual beam paths)
- Measurement tool
- Text annotation tool
- Zoom controls

---

## Beam Propagation

The application supports both manual and physics-based beam drawing, allowing users to choose their preferred workflow.

### Mode 1: Manual Beams
User draws beam paths manually:
- Click-drag to create beam segments
- Snap to element surfaces
- Adjustable line weight and style
- User-assigned colors per beam
- Full artistic control

### Mode 2: Assisted Propagation
Semi-automatic ray tracing:
- Define source beam
- Algorithm suggests paths based on element positions
- User confirms/adjusts each segment
- Handles splits at beam splitters
- Best of both worlds

### Mode 3: Geometric Ray Trace (Simulation)
Automatic propagation using geometric optics:
- Reflection angles calculated automatically
- Refraction at interfaces (Snell's law)
- Focal point convergence for lenses
- Multiple rays to show beam behavior (cone, parallel bundle)
- Gaussian beam visualization (waist, divergence)
- **Toggle**: User can switch simulation on/off per beam
- **Override**: Manual adjustments always possible on top of simulation

---

## File Format

### Native Format: `.optsk` (OpticSketch)

JSON-based format for maximum compatibility:

```json
{
  "version": "1.0",
  "metadata": {
    "title": "Michelson Interferometer",
    "author": "Dr. Smith",
    "created": "2025-01-15T10:30:00Z",
    "modified": "2025-01-15T14:22:00Z"
  },
  "canvas": {
    "width": 800,
    "height": 600,
    "unit": "mm",
    "grid_spacing": 25,
    "background": "#ffffff"
  },
  "style": {
    "preset": "presentation",
    "overrides": {
      "beam_glow": 0.8,
      "shadow_opacity": 0.3
    }
  },
  "elements": [
    {
      "id": "laser_1",
      "type": "laser",
      "position": { "x": 50, "y": 300 },
      "rotation": 0,
      "params": {
        "wavelength": 633,
        "label": "HeNe",
        "beam_diameter": 2
      },
      "style_overrides": {},
      "locked": false,
      "layer": 0
    },
    {
      "id": "bs_1", 
      "type": "beam_splitter_cube",
      "position": { "x": 200, "y": 300 },
      "rotation": 45,
      "params": {
        "ratio": "50:50",
        "size": 25
      }
    }
  ],
  "beams": [
    {
      "id": "beam_1",
      "wavelength": 633,
      "segments": [
        { "from": "laser_1", "to": "bs_1", "port": "input" },
        { "from": "bs_1", "port": "transmitted", "to": "mirror_1" }
      ]
    }
  ],
  "annotations": [
    {
      "type": "text",
      "content": "Reference Arm",
      "position": { "x": 350, "y": 150 },
      "font_size": 12
    }
  ]
}
```

### Import Formats
- JSON (generic)
- SVG (element positions only)

### Export Formats
- **SVG**: Vector graphics, editable in Inkscape/Illustrator
- **PDF**: Publication-ready, vector
- **PNG**: Raster, configurable DPI (72-600)
- **EPS**: Legacy format for some journals
- **LaTeX/TikZ**: Code generation for direct inclusion in TeX documents

---

## Technical Architecture

### Stack
- **Language**: C++17
- **UI Framework**: Dear ImGui (docking branch)
- **Rendering**: OpenGL 3.3+ Core Profile
- **Windowing**: GLFW
- **Math**: GLM
- **JSON**: nlohmann/json
- **File Dialogs**: Native File Dialog Extended (NFDe)
- **Image Export**: stb_image_write
- **PDF Export**: libharu or cairo
- **SVG Export**: Custom writer (simple XML)

### Project Structure
```
opticsketch/
├── src/
│   ├── main.cpp
│   ├── app/
│   │   ├── application.cpp/.h
│   │   ├── window.cpp/.h
│   │   └── input.cpp/.h
│   ├── ui/
│   │   ├── ui_manager.cpp/.h
│   │   ├── theme.cpp/.h                # Moonlight theme setup
│   │   ├── viewport.cpp/.h
│   │   ├── library_panel.cpp/.h
│   │   ├── properties_panel.cpp/.h
│   │   ├── custom_element_wizard.cpp/.h
│   │   └── toolbar.cpp/.h
│   ├── core/
│   │   ├── project.cpp/.h
│   │   ├── element.cpp/.h
│   │   ├── element_definition.cpp/.h
│   │   ├── library_manager.cpp/.h
│   │   ├── beam.cpp/.h
│   │   ├── canvas.cpp/.h
│   │   └── scene.cpp/.h
│   ├── camera/
│   │   ├── camera.cpp/.h
│   │   ├── camera_controller.cpp/.h
│   │   └── view_presets.cpp/.h
│   ├── physics/
│   │   ├── ray.cpp/.h
│   │   ├── ray_tracer.cpp/.h
│   │   ├── snell.cpp/.h
│   │   ├── gaussian_beam.cpp/.h
│   │   └── intersection.cpp/.h
│   ├── render/
│   │   ├── renderer.cpp/.h
│   │   ├── shader.cpp/.h
│   │   ├── framebuffer.cpp/.h
│   │   ├── mesh.cpp/.h
│   │   ├── mesh_generator.cpp/.h
│   │   ├── mesh_loader.cpp/.h        # OBJ, GLB, STL import
│   │   ├── beam_renderer.cpp/.h
│   │   ├── thumbnail_renderer.cpp/.h  # Element thumbnail generation
│   │   ├── styles/
│   │   │   ├── style_base.cpp/.h
│   │   │   ├── schematic_style.cpp/.h
│   │   │   ├── presentation_style.cpp/.h
│   │   │   └── technical_style.cpp/.h
│   │   └── post_process/
│   │       ├── bloom.cpp/.h
│   │       ├── antialiasing.cpp/.h
│   │       └── dof.cpp/.h
│   ├── export/
│   │   ├── exporter.cpp/.h
│   │   ├── svg_exporter.cpp/.h
│   │   ├── pdf_exporter.cpp/.h
│   │   └── png_exporter.cpp/.h
│   └── utils/
│       ├── file_io.cpp/.h
│       ├── platform.cpp/.h           # Platform-specific paths
│       └── math_utils.cpp/.h
├── assets/
│   ├── shaders/
│   │   ├── basic.vert/.frag
│   │   ├── beam.vert/.frag
│   │   ├── glass.vert/.frag
│   │   ├── metal.vert/.frag
│   │   ├── bloom.frag
│   │   └── fxaa.frag
│   ├── fonts/
│   │   ├── Inter-Regular.ttf         # Primary UI font
│   │   ├── Inter-Bold.ttf            # Headers
│   │   ├── JetBrainsMono-Regular.ttf # Monospace for values
│   │   └── fontawesome-webfont.ttf   # Icons (optional)
│   ├── icons/
│   └── library/
│       └── builtin/
│           ├── _categories.json       # Category definitions
│           ├── sources/
│           │   ├── laser_generic.optelem
│           │   ├── laser_hene.optelem
│           │   └── ...
│           ├── mirrors/
│           │   ├── mirror_flat_1inch.optelem
│           │   ├── mirror_flat_2inch.optelem
│           │   └── ...
│           ├── lenses/
│           │   ├── lens_planoconvex_25mm.optelem
│           │   └── ...
│           ├── beamsplitters/
│           ├── filters/
│           ├── apertures/
│           ├── prisms/
│           ├── detectors/
│           ├── mounts/
│           └── thumbnails/            # Pre-generated thumbnails
├── third_party/
│   ├── imgui/
│   ├── glfw/
│   ├── glad/
│   ├── glm/
│   ├── json/
│   ├── nfd/
│   ├── stb/
│   └── tinyobjloader/                # For OBJ import
├── CMakeLists.txt
├── LICENSE
├── README.md
└── DESIGN.md                          # This document
```

### Rendering Pipeline

```
┌─────────────┐     ┌─────────────┐     ┌─────────────┐
│   Scene     │────▶│  3D Render  │────▶│    Post     │
│  Elements   │     │ (with depth)│     │  Processing │
└─────────────┘     └─────────────┘     └─────────────┘
       │                   │                   │
       │            ┌──────┴──────┐            │
       │            │   Camera    │            │
       │            │ Ortho/Persp │            │
       │            └─────────────┘            │
       │                                       │
       │            ┌─────────────┐            │
       └───────────▶│   Beam      │────────────┘
                    │   Pass      │
                    │ (additive)  │
                    └─────────────┘
                           │
                    ┌─────────────┐
                    │   ImGui     │
                    │  Composite  │
                    └─────────────┘
                           │
                    ┌─────────────┐
                    │   Display   │
                    └─────────────┘
```

1. **Scene Pass**: Render all optical elements with depth buffer (3D meshes)
2. **Beam Pass**: Render laser beams with additive blending (volumetric in 3D)
3. **Post-Process**: Apply bloom (presentation style), FXAA, depth of field (optional)
4. **UI Composite**: Overlay ImGui interface
5. **Display**: Present to screen

### Camera System
- **2D Mode**: Fixed orthographic top-down, no depth
- **3D Orthographic**: Rotatable, no perspective distortion, good for technical views
- **3D Perspective**: Full camera control, depth perception, presentation quality
- **Presets**: Top, Front, Side, Isometric (45°), Custom saved views

---

## Development Roadmap

### Phase 1: Foundation (MVP) — COMPLETE
- [x] Basic ImGui + OpenGL application scaffold
- [x] 3D viewport with camera system (ortho + perspective)
- [x] Camera controls (pan, zoom, orbit)
- [x] Drag & drop from library
- [x] 5 basic elements (laser, mirror, lens, beam splitter, detector)
- [x] Manual beam drawing (3D line segments)
- [x] Save/load project files (.optsk)
- [x] PNG export
- [x] OBJ mesh import (tinyobjloader, library panel, drag-drop)
- [x] Selection system (click, outliner, gizmo)
- [x] Move/Rotate/Scale gizmos (Maya-style)
- [x] Properties panel (transform, state, label)
- [x] Undo/redo system (Ctrl+Z/Y — add, remove, transform)
- [x] Copy/cut/paste (Ctrl+C/X/V)
- [x] Frame selected (F) / Frame all (A)
- [x] GPU geometry caching (prototype + mesh + beam buffers)
- [x] Delete elements/beams (Del/Backspace)

### Phase 2: Polish & Completeness — COMPLETE
- [x] Full element library (~30 items, 14 element types, 12 categories)
- [x] New geometry generators (box, annular ring, triangular prism)
- [x] Viewport element labels (per-element toggle + global View menu toggle)
- [x] Grid scale indicator (tick marks + distance labels on viewport edges)
- [x] Per-element "Show Label" property (Properties panel checkbox, saved/loaded)
- [x] Layers system (basic — per-element layer property)
- [x] Undo/redo system
- [x] Custom style editor (element colors, viewport, selection, lighting, snapping)
- [x] Annotations and labels (3D billboards with drag, color, font size)
- [x] Keyboard shortcuts customization (rebindable, save/load, shortcuts panel)
- [x] Multi-select (Shift+click, box select, Ctrl+A, batch properties)
- [x] Snap to grid / snap to element (X toggle, configurable spacing/radius)
- [x] Modern font loading (Segoe UI / system fonts fallback)
- [x] Smooth camera mode switching (perspective ↔ ortho ↔ top-down preserves framing)
- [x] Library panel: tab-based category selector (replaced dropdown with scrollable tab bar)

### Phase 3: Advanced Features — COMPLETE
- [x] Gaussian beam propagation (waist, divergence, Rayleigh range, envelope rendering)
- [x] TikZ/LaTeX export (standalone .tex with tikzpicture, elements/beams/annotations/measurements)
- [x] Template library (8 setups: Michelson, Mach-Zehnder, Fabry-Perot, Beam Expander, 4f, Spectroscopy, Fiber, Polarimeter)
- [x] Element grouping (Ctrl+G/Ctrl+Shift+G, auto-select group members, undo/redo, save/load)
- [x] Copy/paste between projects
- [x] View presets (save/recall named camera states from View menu)
- [x] Measurement tool (two-click placement, dimension line with serifs, distance display, M shortcut)
- [x] JPEG export (stb_image_write, quality 90)
- [x] PDF export (single-page, JPEG-compressed image via minimal PDF generator)

### Phase 4: Physics & Visuals — COMPLETE
- [x] SVG export (XZ projection, elements/beams/annotations/measurements as SVG primitives)
- [x] Schematic style renderer (flat colors, dark wireframe outlines on all elements, white background)
- [x] Optical properties per element (OpticalType, IOR, reflectivity, transmissivity, focal length, curvature)
- [x] Geometric ray tracer with Snell's law (reflection, refraction, Fresnel splitting, total internal reflection)
- [x] Interactive auto-trace mode (Optics menu, re-traces every frame when elements move)
- [x] Lens focal point markers (orange X markers at ±f along lens axis, toggle in style editor)
- [x] Glass and metal shaders (metallic, roughness, transparency, Fresnel IOR — material.frag)
- [x] Presentation style with bloom/glow (HDR FBO, bright extraction, Gaussian blur, Reinhard tone mapping)
- [x] Outliner multi-selection (Click, Ctrl+Click toggle, Shift+Click range select)
- [x] HDRI environment map reflections (equirectangular .hdr loading, Fresnel-weighted reflections on metallic/glossy surfaces in Presentation mode)
- [x] Gradient viewport background (top/bottom color gradient, works in all modes except Schematic)

### Phase 5: Killer Features — COMPLETE
- [x] Publication-quality SVG/TikZ export with proper ISO optical symbols (14 element types)
- [x] Snap-to-beam (auto-snap elements onto beam paths, auto-orient perpendicular to beam)
- [x] Animation/video export (turntable, beam propagation, parameter sweep — PNG sequence, GIF, MP4 via ffmpeg)
- [x] Improved Schematic mode (no grid, pure black wireframe outlines, clean white background)
- [x] Per-element ray tracer behavior for all library types:
  - Filter: attenuates intensity + color tinting
  - Aperture: blocks rays outside central opening, passes through center
  - Screen: absorbs rays (same as Detector)
  - Fiber Coupler: redirects ray along fiber axis with coupling loss
  - Lens: thin-lens model using focal length (rays converge at focal point)
  - Grating: wavelength-dependent diffraction (grating equation, 0th and ±1st orders)
- [x] Wavelength tracking in ray tracer (propagated through all interactions)
- [x] New optical property fields (aperture diameter, grating line density, filter color)
- [x] Properties panel UI for all new optical parameters
- [x] Easing functions for animation export (linear, ease in, ease out, ease in/out)
- [x] Multi-ray sources (configurable ray count + beam width per laser, parallel collimated beams)
- [x] White light mode (7 spectral wavelengths per source for dispersion demos)
- [x] Wavelength-to-RGB spectral color mapping (traced beams render in their actual visible spectrum color)
- [x] Cauchy dispersion model (wavelength-dependent IOR: n(λ) = A + B/λ², BK7 defaults for lenses/prisms)
- [x] Chromatic aberration (lenses compute wavelength-dependent focal length)
- [x] Intensity-based beam rendering (alpha modulation shows power loss through filters, splitters, etc.)

### Phase 6: Nice-to-Have
- [ ] Circular aperture clipping (currently rectangular)
- [ ] ABCD matrix Gaussian beam propagation through optics (waist transformation through lenses)
- [ ] Thick lens / curved surface ray tracing (sphere intersection instead of AABB)
- [ ] Basic polarization (Jones vectors, polarizers, waveplates, s/p Fresnel)
- [ ] Detector readout (accumulated intensity display on detector/screen elements)
- [ ] Resonator/cavity simulation (multi-pass bouncing for Fabry-Perot setups)
- [ ] Multi-beam interference visualization
- [ ] Plugin system for custom elements
- [ ] Collaboration features (shared projects)
- [ ] Dark/light theme toggle

### Phase 7: Alpha Feedback Resolution — COMPLETE (Batch 1)

External alpha-tester reports are tracked in `ALPHA_FEEDBACK.md`. Each batch lists the original feedback alongside the resolution status; this section summarizes which items have landed.

**Batch 1 (2026-04-27) — fixed:**
- [x] Viewport click-select resolves on mouse-down (was deferred to release and silently dropped on cursor jitter)
- [x] Lens focal length derived every frame from `(n, R1, R2)` via the lensmaker equation; standalone editable field removed
- [x] Properties panel hides physically-meaningless optical fields per element type (no IOR on apertures/mirrors/detectors)
- [x] Lens gained inline Tint (color) and Transparency controls; Filter gained Transparency
- [x] Camera auto-frames the scene after every mode switch — no more blank viewport going 2D → 3D
- [x] Camera drag accepts Alt as well as Ctrl (Maya/Blender muscle memory)
- [x] Preferences panel with global font-scale slider; reachable from Edit → Preferences and Window → Preferences
- [x] Default first-run docking layout written on first launch
- [x] Toolbox tools show multi-line tooltips on hover (name, hotkey, how-to)
- [x] Beam-splitter wireframe shows the internal 45° diagonal plus an arrow on the input face
- [x] View menu has a Background submenu (mode + color pickers) for quick access

**Batch 1 — deferred:**
- [ ] 3D model fidelity pass (tester rated this low priority)

---

## References & Inspiration

### Vendor 3D CAD Models (Free Downloads)

Good news! Major optical component vendors provide free STEP/IGES CAD models for most products. OpticSketch can import these directly.

#### Direct from Vendors

| Vendor | Availability | Format | Access |
|--------|--------------|--------|--------|
| **Thorlabs** | ✅ Most products | STEP, IGES | Direct download on each product page |
| **Newport/MKS** | ✅ Most products | STEP | Direct download on product pages |
| **Edmund Optics** | ✅ TECHSPEC products | STEP, IGES | Via TraceParts integration |
| **OptoSigma** | ✅ Selected products | STEP | On product pages |
| **Olympus/Evident** | ✅ OEM components | STEP | Request form |

#### Aggregator Platforms (Free)

| Platform | URL | Content |
|----------|-----|---------|
| **3DOptix** | 3doptix.com | Thorlabs, Newport, OptoSigma catalogs with STEP files |
| **TraceParts** | traceparts.com | Edmund Optics full catalog, multiple formats |
| **3D ContentCentral** | 3dcontentcentral.com | Thorlabs supplier catalog |
| **GrabCAD** | grabcad.com | Community uploads, mixed quality |
| **3DFindit** | 3dfindit.com | Thorlabs and others |

#### How to Import Vendor Models

```cpp
// Workflow for importing a Thorlabs lens:
// 1. Go to thorlabs.com/thorproduct.cfm?partnumber=LA1050-A
// 2. Click "STEP" download button on product page
// 3. In OpticSketch: File > Import Element > From STEP...
// 4. Assign physics type (lens), enter focal length, material
// 5. Save to user library with vendor/part number metadata

struct VendorImport {
    std::string vendor;        // "Thorlabs"
    std::string partNumber;    // "LA1050-A"
    std::string datasheetUrl;  // Link to product page
    fs::path meshPath;         // Imported STEP converted to internal format
    
    // User must assign:
    std::string physicsType;   // "lens"
    nlohmann::json physicsParams; // focal_length, material, etc.
};
```

#### Import Wizard UI

```
┌─────────────────────────────────────────────────────────────────┐
│              IMPORT VENDOR ELEMENT                        [X]   │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  Source File: [LA1050-A-Step.step              ] [Browse...]    │
│                                                                 │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │              3D PREVIEW                                 │   │
│  │                  ┌─────┐                                │   │
│  │                 /       \                               │   │
│  │                (         )                              │   │
│  │                 \_______/                               │   │
│  │                                                         │   │
│  │   Vertices: 4,892    Triangles: 9,780                  │   │
│  │   Bounds: 25.4 × 25.4 × 8.3 mm                         │   │
│  └─────────────────────────────────────────────────────────┘   │
│                                                                 │
│  VENDOR INFORMATION                                             │
│  ┌───────────────────┬─────────────────────────────────────┐   │
│  │ Vendor:           │ [Thorlabs                       ▼]  │   │
│  │ Part Number:      │ [LA1050-A                        ]  │   │
│  │ Product URL:      │ [https://thorlabs.com/...        ]  │   │
│  └───────────────────┴─────────────────────────────────────┘   │
│                                                                 │
│  PHYSICS TYPE                                                   │
│  ○ Source (laser, LED)      ○ Beam Splitter                    │
│  ● Lens                     ○ Filter/Polarizer                 │
│  ○ Mirror                   ○ Detector                         │
│  ○ Prism/Grating            ○ Aperture                         │
│  ○ Other (no ray interaction)                                   │
│                                                                 │
│  LENS PARAMETERS (auto-detected where possible)                 │
│  ┌───────────────────┬─────────────────────────────────────┐   │
│  │ Type:             │ [Plano-Convex                  ▼]  │   │
│  │ Focal Length:     │ [100        ] mm                    │   │
│  │ Diameter:         │ [25.4       ] mm  (from mesh)       │   │
│  │ Material:         │ [N-BK7                         ▼]  │   │
│  │ Coating:          │ [AR 350-700nm (A)              ▼]  │   │
│  └───────────────────┴─────────────────────────────────────┘   │
│                                                                 │
│  □ Add to Favorites after import                                │
│                                                                 │
├─────────────────────────────────────────────────────────────────┤
│                              [Cancel]  [Import to Library]      │
└─────────────────────────────────────────────────────────────────┘
```

#### Vendor Preset Configurations

To simplify import, we include preset configurations for known vendor part number patterns:

```json
{
  "vendor_presets": {
    "thorlabs": {
      "url_pattern": "https://www.thorlabs.com/thorproduct.cfm?partnumber={part_number}",
      "part_patterns": [
        {
          "regex": "^LA\\d{4}",
          "type": "lens",
          "subtype": "plano_convex",
          "material": "N-BK7"
        },
        {
          "regex": "^LB\\d{4}",
          "type": "lens", 
          "subtype": "bi_convex",
          "material": "N-BK7"
        },
        {
          "regex": "^PF\\d{2}-\\d{3}",
          "type": "mirror",
          "subtype": "flat",
          "coating": "protected_silver"
        },
        {
          "regex": "^KM\\d{3}",
          "type": "mount",
          "subtype": "kinematic_mirror"
        }
      ]
    },
    "newport": {
      "url_pattern": "https://www.newport.com/p/{part_number}",
      "part_patterns": [...]
    },
    "edmund": {
      "url_pattern": "https://www.edmundoptics.com/p/{part_number}",
      "part_patterns": [...]
    }
  }
}
```

### Zemax Catalog Integration (Future)

Thorlabs, Edmund Optics, and others publish Zemax lens catalogs with full prescription data. Future versions could import these:

```
# Thorlabs Zemax catalog entry format
SURF 1
  TYPE STANDARD
  CURV 0.03875969
  DISZ 5.3
  GLAS N-BK7
SURF 2
  TYPE STANDARD
  CURV 0
  DISZ 0
```

This would allow automatic calculation of focal lengths and accurate ray tracing.

---

### CI/CD: GitHub Actions for Multiplatform Builds

```yaml
# .github/workflows/build.yml
name: Build

on:
  push:
    branches: [ main ]
  pull_request:
    branches: [ main ]

jobs:
  build-linux:
    runs-on: ubuntu-22.04
    steps:
      - uses: actions/checkout@v4
        with:
          submodules: recursive
      
      - name: Install dependencies
        run: |
          sudo apt update
          sudo apt install -y libglfw3-dev libgl1-mesa-dev \
            libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev \
            libgtk-3-dev
      
      - name: Configure
        run: cmake -B build -DCMAKE_BUILD_TYPE=Release
      
      - name: Build
        run: cmake --build build --parallel
      
      - name: Upload artifact
        uses: actions/upload-artifact@v4
        with:
          name: opticsketch-linux
          path: build/opticsketch

  build-windows:
    runs-on: windows-latest
    steps:
      - uses: actions/checkout@v4
        with:
          submodules: recursive
      
      - name: Configure
        run: cmake -B build -G "Visual Studio 17 2022" -A x64
      
      - name: Build
        run: cmake --build build --config Release
      
      - name: Upload artifact
        uses: actions/upload-artifact@v4
        with:
          name: opticsketch-windows
          path: build/Release/opticsketch.exe
```

---

### Existing Tools (Competitors/Alternatives)
- **OptGeo** - Open source, very basic
- **Inkscape + optical symbols library** - Flexible but slow workflow
- **PowerPoint/Keynote** - What everyone actually uses (poorly)
- **LaTeX TikZ** - Powerful but steep learning curve
- **Zemax/OpticStudio** - Overkill, expensive, simulation-focused

### Visual References
- Thorlabs catalog schematics
- Newport application notes
- Nature Photonics figures
- Physical Review journal figures

---

## Design Decisions

| Question | Decision |
|----------|----------|
| Wavelength colors | User-assigned (not automatic by λ) |
| 3D Support | Yes - Orthographic and Perspective views |
| Physics simulation | Both manual and simulated modes |
| Name | **OpticSketch** |
| License | **MIT** (fully open source) |

---

## Implementation Guide (for Claude Code)

This section contains precise instructions for implementing OpticSketch. Follow these specifications when developing.

### Build System Setup

**CMake minimum version**: 3.20
**C++ Standard**: C++17
**Platforms**: Linux (Ubuntu 20.04+, Debian 11+), Windows 10/11

#### Linux Setup (Ubuntu/Debian)

```bash
# Install dependencies
sudo apt update
sudo apt install -y build-essential cmake git \
    libglfw3-dev libgl1-mesa-dev libxrandr-dev \
    libxinerama-dev libxcursor-dev libxi-dev \
    libgtk-3-dev  # for native file dialogs

# Clone and setup
git clone https://github.com/[username]/opticsketch.git
cd opticsketch
git submodule update --init --recursive

# Build
mkdir build && cd build
cmake ..
make -j$(nproc)

# Run
./opticsketch
```

#### Windows Setup (Visual Studio 2022)

```powershell
# Prerequisites:
# - Visual Studio 2022 with "Desktop development with C++" workload
# - CMake (included with VS or install separately)
# - Git for Windows

# Clone and setup
git clone https://github.com/[username]/opticsketch.git
cd opticsketch
git submodule update --init --recursive

# Generate VS solution
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64

# Build (or open opticsketch.sln in Visual Studio)
cmake --build . --config Release

# Run
.\Release\opticsketch.exe
```

#### Windows Setup (MinGW/MSYS2 alternative)

```bash
# In MSYS2 UCRT64 terminal
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake \
          mingw-w64-ucrt-x86_64-glfw mingw-w64-ucrt-x86_64-glm git

git clone https://github.com/[username]/opticsketch.git
cd opticsketch
git submodule update --init --recursive

mkdir build && cd build
cmake .. -G "MinGW Makefiles"
mingw32-make -j$(nproc)

./opticsketch.exe
```

#### Directory Structure
```bash
# Create directory structure (works on both platforms)
mkdir -p src/{app,ui,core,camera,elements,physics,render/styles,render/post_process,export,utils}
mkdir -p assets/{shaders,fonts,icons}
mkdir -p third_party
```

### Dependencies (with versions)

| Library | Version | Purpose | Include Method |
|---------|---------|---------|----------------|
| GLFW | 3.3.8+ | Windowing, input | git submodule |
| glad | 0.1.36 | OpenGL loader (Core 3.3) | generated, committed |
| Dear ImGui | 1.90+ docking | UI framework | git submodule |
| GLM | 0.9.9.8+ | Math library | git submodule |
| nlohmann/json | 3.11+ | JSON serialization | single header |
| stb_image_write | 1.16 | PNG export | single header |
| nativefiledialog-extended | 1.1+ | File dialogs | git submodule |
| tinyobjloader | 2.0+ | OBJ mesh import | single header |
| tinygltf | 2.8+ | GLB/GLTF mesh import | single header (optional) |

#### Git Submodules Setup

```bash
# Initialize submodules (run once after clone)
git submodule add https://github.com/glfw/glfw.git third_party/glfw
git submodule add -b docking https://github.com/ocornut/imgui.git third_party/imgui
git submodule add https://github.com/g-truc/glm.git third_party/glm
git submodule add https://github.com/btzy/nativefiledialog-extended.git third_party/nfd

# Single-header libraries (download directly)
mkdir -p third_party/json/include/nlohmann
curl -o third_party/json/include/nlohmann/json.hpp \
    https://raw.githubusercontent.com/nlohmann/json/develop/single_include/nlohmann/json.hpp

mkdir -p third_party/stb
curl -o third_party/stb/stb_image_write.h \
    https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h

mkdir -p third_party/tinyobjloader
curl -o third_party/tinyobjloader/tiny_obj_loader.h \
    https://raw.githubusercontent.com/tinyobjloader/tinyobjloader/release/tiny_obj_loader.h

# Optional: tinygltf for GLB/GLTF support
mkdir -p third_party/tinygltf
curl -o third_party/tinygltf/tiny_gltf.h \
    https://raw.githubusercontent.com/syoyo/tinygltf/release/tiny_gltf.h

# Download fonts (Inter + JetBrains Mono)
mkdir -p assets/fonts
# Inter - download from https://rsms.me/inter/ or:
curl -L -o /tmp/inter.zip https://github.com/rsms/inter/releases/download/v4.0/Inter-4.0.zip
unzip -j /tmp/inter.zip "Inter Desktop/Inter-Regular.ttf" -d assets/fonts/
unzip -j /tmp/inter.zip "Inter Desktop/Inter-Bold.ttf" -d assets/fonts/

# JetBrains Mono - download from https://www.jetbrains.com/lp/mono/ or:
curl -L -o /tmp/jbmono.zip https://github.com/JetBrains/JetBrainsMono/releases/download/v2.304/JetBrainsMono-2.304.zip
unzip -j /tmp/jbmono.zip "fonts/ttf/JetBrainsMono-Regular.ttf" -d assets/fonts/

# Generate glad (OpenGL 3.3 Core)
# Go to https://glad.dav1d.de/
# Settings: Language=C/C++, Specification=OpenGL, Profile=Core, Version=3.3
# Download and extract to third_party/glad/
```

#### .gitmodules File

```ini
[submodule "third_party/glfw"]
    path = third_party/glfw
    url = https://github.com/glfw/glfw.git

[submodule "third_party/imgui"]
    path = third_party/imgui
    url = https://github.com/ocornut/imgui.git
    branch = docking

[submodule "third_party/glm"]
    path = third_party/glm
    url = https://github.com/g-truc/glm.git

[submodule "third_party/nfd"]
    path = third_party/nfd
    url = https://github.com/btzy/nativefiledialog-extended.git
```

### CMakeLists.txt Template

```cmake
cmake_minimum_required(VERSION 3.20)
project(OpticSketch VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(OPTICSKETCH_BUILD_TESTS "Build tests" OFF)

# Platform detection
if(WIN32)
    message(STATUS "Building for Windows")
    add_definitions(-DPLATFORM_WINDOWS)
    add_definitions(-DNOMINMAX)  # Prevent Windows.h min/max macros
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
elseif(UNIX AND NOT APPLE)
    message(STATUS "Building for Linux")
    add_definitions(-DPLATFORM_LINUX)
endif()

# Dependencies
add_subdirectory(third_party/glfw)
add_subdirectory(third_party/glm)

# Native File Dialog Extended
add_subdirectory(third_party/nfd)

# ImGui
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/third_party/imgui)
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

# Main executable
file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(opticsketch ${SOURCES} ${IMGUI_SOURCES} third_party/glad/src/glad.c)

target_include_directories(opticsketch PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/third_party/glad/include
    ${CMAKE_SOURCE_DIR}/third_party/json/include
    ${CMAKE_SOURCE_DIR}/third_party/stb
    ${CMAKE_SOURCE_DIR}/third_party/nfd/src/include
    ${CMAKE_SOURCE_DIR}/third_party/tinyobjloader
    ${CMAKE_SOURCE_DIR}/third_party/tinygltf
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_link_libraries(opticsketch PRIVATE glfw glm nfd)

# Platform-specific linking
if(WIN32)
    target_link_libraries(opticsketch PRIVATE opengl32)
    # Hide console window in Release builds
    set_target_properties(opticsketch PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>
    )
elseif(UNIX AND NOT APPLE)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GTK3 REQUIRED gtk+-3.0)
    target_include_directories(opticsketch PRIVATE ${GTK3_INCLUDE_DIRS})
    target_link_libraries(opticsketch PRIVATE 
        GL dl pthread
        ${GTK3_LIBRARIES}
    )
endif()

# Copy assets post-build
add_custom_command(TARGET opticsketch POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:opticsketch>/assets
)

# Install rules
install(TARGETS opticsketch RUNTIME DESTINATION bin)
install(DIRECTORY assets/ DESTINATION bin/assets)
```

### Core Class Specifications

#### Element Base Class
```cpp
// src/elements/element_base.h
#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <string>
#include <nlohmann/json.hpp>

namespace opticsketch {

enum class ElementType {
    Laser, Mirror, FlatMirror, CurvedMirror, 
    Lens, ConvexLens, ConcaveLens, CylindricalLens,
    BeamSplitter, PBS, Dichroic,
    Detector, Camera, Photodiode,
    Filter, Polarizer, NDFilter,
    Aperture, Iris, Pinhole, Slit,
    Prism, Grating, Crystal,
    // ... extend as needed
};

struct Transform {
    glm::vec3 position{0.0f};
    glm::quat rotation{glm::identity<glm::quat>()};
    glm::vec3 scale{1.0f};
    
    glm::mat4 getMatrix() const;
};

class Element {
public:
    virtual ~Element() = default;
    
    // Identification
    std::string id;
    std::string label;
    ElementType type;
    
    // Transform
    Transform transform;
    
    // State
    bool locked = false;
    bool visible = true;
    int layer = 0;
    
    // Serialization
    virtual nlohmann::json toJson() const = 0;
    virtual void fromJson(const nlohmann::json& j) = 0;
    
    // Physics interface
    virtual bool intersectRay(const Ray& ray, HitInfo& hit) const = 0;
    virtual Ray refractRay(const Ray& ray, const HitInfo& hit) const { return ray; }
    virtual Ray reflectRay(const Ray& ray, const HitInfo& hit) const;
    
    // Rendering
    virtual void generateMesh(Mesh& outMesh) const = 0;
    
protected:
    Element(ElementType t) : type(t) {}
};

} // namespace opticsketch
```

#### Camera System
```cpp
// src/camera/camera.h
#pragma once
#include <glm/glm.hpp>

namespace opticsketch {

enum class CameraMode { TopDown2D, Orthographic3D, Perspective3D };

class Camera {
public:
    CameraMode mode = CameraMode::Perspective3D;
    
    // Transform
    glm::vec3 position{0.0f, 5.0f, 10.0f};
    glm::vec3 target{0.0f};
    glm::vec3 up{0.0f, 1.0f, 0.0f};
    
    // Projection params
    float fov = 45.0f;           // Perspective
    float orthoSize = 10.0f;     // Orthographic
    float nearPlane = 0.1f;
    float farPlane = 1000.0f;
    float aspectRatio = 16.0f/9.0f;
    
    // Controls
    float orbitSpeed = 0.5f;
    float panSpeed = 0.01f;
    float zoomSpeed = 0.1f;
    
    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;
    
    void orbit(float deltaX, float deltaY);
    void pan(float deltaX, float deltaY);
    void zoom(float delta);
    void setPreset(const std::string& preset); // "top", "front", "side", "isometric"
};

} // namespace opticsketch
```

#### Ray Tracer
```cpp
// src/physics/ray_tracer.h
#pragma once
#include <glm/glm.hpp>
#include <vector>

namespace opticsketch {

struct Ray {
    glm::vec3 origin;
    glm::vec3 direction;
    float wavelength = 633.0f;  // nm, default HeNe red
    float intensity = 1.0f;
    glm::vec3 color{1.0f, 0.0f, 0.0f};  // user-assigned
};

struct HitInfo {
    glm::vec3 point;
    glm::vec3 normal;
    float distance;
    Element* element = nullptr;
    bool entering = true;  // entering or exiting medium
};

class RayTracer {
public:
    // Settings
    int maxBounces = 50;
    float minIntensity = 0.001f;
    
    // Trace a ray through the scene
    std::vector<Ray> trace(const Ray& initial, const std::vector<Element*>& elements);
    
    // Physics
    static glm::vec3 reflect(const glm::vec3& incident, const glm::vec3& normal);
    static glm::vec3 refract(const glm::vec3& incident, const glm::vec3& normal, float n1, float n2);
    static float fresnelReflectance(const glm::vec3& incident, const glm::vec3& normal, float n1, float n2);
    
    // Material indices of refraction
    static constexpr float IOR_AIR = 1.0003f;
    static constexpr float IOR_GLASS = 1.5168f;      // BK7
    static constexpr float IOR_FUSED_SILICA = 1.458f;
};

} // namespace opticsketch
```

#### Project File Format
```cpp
// src/core/project.h
#pragma once
#include <string>
#include <vector>
#include <memory>
#include <nlohmann/json.hpp>

namespace opticsketch {

struct ProjectMetadata {
    std::string title;
    std::string author;
    std::string created;    // ISO 8601
    std::string modified;   // ISO 8601
    std::string version = "1.0";
};

struct CanvasSettings {
    float width = 800.0f;   // mm
    float height = 600.0f;
    float depth = 400.0f;   // for 3D
    std::string unit = "mm";
    float gridSpacing = 25.0f;
    glm::vec3 backgroundColor{1.0f};
};

struct StyleSettings {
    std::string preset = "presentation";  // schematic, presentation, technical, custom
    float beamGlow = 0.8f;
    float shadowOpacity = 0.3f;
    float lineWeight = 1.0f;
    // ... extensible
};

class Project {
public:
    ProjectMetadata metadata;
    CanvasSettings canvas;
    StyleSettings style;
    std::vector<std::unique_ptr<Element>> elements;
    std::vector<Beam> beams;
    
    // File operations
    bool save(const std::string& path);
    bool load(const std::string& path);
    
    // JSON conversion
    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json& j);
    
    // Element management
    Element* addElement(ElementType type);
    void removeElement(const std::string& id);
    Element* findElement(const std::string& id);
    
    // Helpers
    std::string generateUniqueId(const std::string& prefix);
};

} // namespace opticsketch
```

#### Library Manager
```cpp
// src/core/library_manager.h
#pragma once
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <filesystem>
#include <nlohmann/json.hpp>

namespace opticsketch {

namespace fs = std::filesystem;

struct ElementDefinition {
    // Meta
    std::string id;
    std::string name;
    std::string description;
    std::string category;
    std::string subcategory;
    std::vector<std::string> tags;
    std::optional<std::string> vendor;
    std::optional<std::string> partNumber;
    
    // Source
    enum class Source { Builtin, User, Community };
    Source source;
    fs::path filePath;
    
    // Geometry
    enum class GeometryType { Procedural, Mesh, Primitive, Compound };
    GeometryType geometryType;
    std::string generator;  // For procedural
    fs::path meshPath;      // For mesh type
    nlohmann::json geometryParams;
    
    // Physics
    std::string physicsType; // source, mirror, lens, etc.
    nlohmann::json physicsParams;
    
    // Rendering
    nlohmann::json renderingParams;
    
    // Parameters (user-adjustable)
    struct Parameter {
        std::string id;
        std::string name;
        std::string type;  // float, int, enum, bool
        std::string unit;
        nlohmann::json defaultValue;
        std::optional<float> min, max;
        std::vector<std::string> enumOptions;
        std::vector<std::string> affects;  // paths to update
    };
    std::vector<Parameter> parameters;
    
    // Thumbnail
    fs::path thumbnailPath;
    
    // Load from .optelem file
    static std::optional<ElementDefinition> loadFromFile(const fs::path& path);
    bool saveToFile(const fs::path& path) const;
};

struct LibraryFilter {
    std::string searchText;
    std::vector<std::string> tags;
    std::string category;
    std::string subcategory;
    
    bool showBuiltin = true;
    bool showUser = true;
    bool showCommunity = true;
    std::optional<std::string> vendor;
    
    // Parameter ranges
    std::optional<std::pair<float, float>> focalLengthRange;
    std::optional<std::pair<float, float>> diameterRange;
    
    enum class SortBy { Name, Category, RecentlyUsed, MostUsed };
    SortBy sortBy = SortBy::Name;
};

class LibraryManager {
public:
    LibraryManager();
    ~LibraryManager();
    
    // Initialization
    void loadLibraries();
    void loadBuiltinLibrary();
    void loadUserLibrary();
    void scanCommunityLibrary();  // Future
    
    // Paths (platform-specific)
    fs::path getBuiltinLibraryPath() const;
    fs::path getUserLibraryPath() const;
    
    // Query
    std::vector<const ElementDefinition*> search(const LibraryFilter& filter) const;
    const ElementDefinition* getElement(const std::string& id) const;
    std::vector<std::string> getCategories() const;
    std::vector<std::string> getSubcategories(const std::string& category) const;
    std::vector<std::string> getAllTags() const;
    
    // User library management
    bool addUserElement(const ElementDefinition& def);
    bool removeUserElement(const std::string& id);
    bool updateUserElement(const ElementDefinition& def);
    bool importElement(const fs::path& filepath);
    bool exportElement(const std::string& id, const fs::path& destination);
    
    // Favorites & recent
    void addToFavorites(const std::string& id);
    void removeFromFavorites(const std::string& id);
    std::vector<std::string> getFavorites() const;
    void recordUsage(const std::string& id);
    std::vector<std::string> getRecentlyUsed(int count = 10) const;
    
    // Element instantiation
    std::unique_ptr<Element> createInstance(const std::string& definitionId) const;
    
    // Thumbnails
    void generateThumbnail(const std::string& id);
    void regenerateAllThumbnails();
    
private:
    std::vector<ElementDefinition> m_elements;
    std::vector<std::string> m_favorites;
    std::vector<std::pair<std::string, time_t>> m_usageHistory;
    
    nlohmann::json m_categories;  // From _categories.json
    
    void loadElementsFromDirectory(const fs::path& dir, ElementDefinition::Source source);
    bool matchesFilter(const ElementDefinition& def, const LibraryFilter& filter) const;
};

} // namespace opticsketch
```

#### Mesh Generator Interface
```cpp
// src/render/mesh_generator.h
#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <nlohmann/json.hpp>

namespace opticsketch {

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
};

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    glm::vec3 boundsMin;
    glm::vec3 boundsMax;
    
    // OpenGL handles (set after upload)
    uint32_t VAO = 0, VBO = 0, EBO = 0;
    
    void calculateBounds();
    void calculateNormals();
    void upload();  // To GPU
    void destroy();
};

class MeshGenerator {
public:
    // Generate mesh from element definition
    static Mesh generate(const std::string& generator, const nlohmann::json& params);
    
    // Specific generators
    static Mesh lensPlanoConvex(float diameter, float centerThickness, float edgeThickness, float radius);
    static Mesh lensPlanoConcave(float diameter, float centerThickness, float edgeThickness, float radius);
    static Mesh lensBiConvex(float diameter, float centerThickness, float radius1, float radius2);
    static Mesh lensBiConcave(float diameter, float centerThickness, float radius1, float radius2);
    static Mesh lensCylindrical(float width, float height, float thickness, float radius, bool convex);
    
    static Mesh mirrorFlat(float width, float height, float thickness);
    static Mesh mirrorCurved(float diameter, float thickness, float radius, bool concave);
    static Mesh mirrorParabolic(float diameter, float focalLength, float thickness);
    
    static Mesh prismTriangular(float size, float height, float apexAngle);
    static Mesh prismRightAngle(float legSize, float height);
    
    static Mesh beamSplitterCube(float size);
    static Mesh beamSplitterPlate(float width, float height, float thickness, float angle);
    
    static Mesh apertureCircular(float outerDiameter, float innerDiameter, float thickness);
    static Mesh apertureRectangular(float outerWidth, float outerHeight, float innerWidth, float innerHeight, float thickness);
    
    static Mesh postCylindrical(float diameter, float height);
    static Mesh baseRectangular(float width, float depth, float height);
    
    // Import external mesh
    static Mesh loadOBJ(const std::string& path);
    static Mesh loadGLB(const std::string& path);
    static Mesh loadSTL(const std::string& path);
    static Mesh loadSTEP(const std::string& path);  // Via OpenCASCADE or similar
    
private:
    // Helpers
    static void addCylinderRing(std::vector<Vertex>& verts, std::vector<uint32_t>& inds,
                                 float radius, float y, int segments, const glm::vec3& normal);
    static void addSphericalCap(std::vector<Vertex>& verts, std::vector<uint32_t>& inds,
                                 float radius, float startY, bool convex, int segments, int rings);
    static void addDisk(std::vector<Vertex>& verts, std::vector<uint32_t>& inds,
                        float radius, float y, const glm::vec3& normal, int segments);
};

} // namespace opticsketch
```

#### Library Panel (ImGui)
```cpp
// src/ui/library_panel.h
#pragma once
#include "core/library_manager.h"
#include "render/framebuffer.h"
#include <imgui.h>

namespace opticsketch {

class LibraryPanel {
public:
    LibraryPanel(LibraryManager& library);
    
    void render();
    
    // Drag & drop
    bool isDragging() const { return m_dragging; }
    const ElementDefinition* getDraggedElement() const { return m_draggedElement; }
    void clearDrag() { m_dragging = false; m_draggedElement = nullptr; }
    
private:
    LibraryManager& m_library;
    
    // UI State
    enum class Tab { All, Sources, Mirrors, Lenses, Splitters, Filters, 
                     Prisms, Apertures, Detectors, Fiber, Mounts, Custom };
    Tab m_currentTab = Tab::All;
    
    char m_searchBuffer[256] = "";
    std::string m_vendorFilter = "All";
    bool m_showFavoritesOnly = false;
    float m_gridSize = 80.0f;  // Thumbnail size
    bool m_gridView = true;    // Grid vs list
    
    // Preview
    const ElementDefinition* m_selectedElement = nullptr;
    Framebuffer m_previewFBO;
    float m_previewRotation = 0.0f;
    
    // Drag state
    bool m_dragging = false;
    const ElementDefinition* m_draggedElement = nullptr;
    
    // Rendering
    void renderTabs();
    void renderSearchBar();
    void renderElementGrid(const std::vector<const ElementDefinition*>& elements);
    void renderElementList(const std::vector<const ElementDefinition*>& elements);
    void renderElementThumbnail(const ElementDefinition* elem, float size);
    void renderPreviewPanel();
    void renderInfoPanel();
    
    // Helpers
    std::vector<const ElementDefinition*> getFilteredElements();
    LibraryFilter buildFilter();
    ImU32 getCategoryColor(const std::string& category);
};

// ImGui rendering implementation sketch
void LibraryPanel::render() {
    ImGui::Begin("Element Library", nullptr, ImGuiWindowFlags_NoScrollbar);
    
    // Top tabs
    renderTabs();
    
    // Search bar with vendor dropdown and favorites toggle
    renderSearchBar();
    
    ImGui::Separator();
    
    // Split: left = grid, right = preview
    float panelWidth = ImGui::GetContentRegionAvail().x;
    float previewWidth = 250.0f;
    
    // Element grid/list
    ImGui::BeginChild("ElementsPane", ImVec2(panelWidth - previewWidth - 10, 0), true);
    auto elements = getFilteredElements();
    
    if (m_gridView) {
        renderElementGrid(elements);
    } else {
        renderElementList(elements);
    }
    ImGui::EndChild();
    
    ImGui::SameLine();
    
    // Preview panel
    ImGui::BeginChild("PreviewPane", ImVec2(previewWidth, 0), true);
    if (m_selectedElement) {
        renderPreviewPanel();
        ImGui::Separator();
        renderInfoPanel();
    }
    ImGui::EndChild();
    
    // Status bar
    ImGui::Separator();
    ImGui::Text("Showing %zu of %zu elements", elements.size(), m_library.getTotalCount());
    ImGui::SameLine(panelWidth - 200);
    ImGui::SetNextItemWidth(150);
    ImGui::SliderFloat("##GridSize", &m_gridSize, 50.0f, 150.0f, "Size: %.0f");
    
    ImGui::End();
}

void LibraryPanel::renderTabs() {
    const char* tabNames[] = { "ALL", "LASER", "MIRROR", "LENS", "BS", 
                               "FILTER", "PRISM", "APERT", "DETECT", 
                               "FIBER", "MOUNT", "CUSTOM" };
    Tab tabs[] = { Tab::All, Tab::Sources, Tab::Mirrors, Tab::Lenses, Tab::Splitters,
                   Tab::Filters, Tab::Prisms, Tab::Apertures, Tab::Detectors,
                   Tab::Fiber, Tab::Mounts, Tab::Custom };
    
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
    for (int i = 0; i < 12; i++) {
        if (i > 0) ImGui::SameLine();
        
        bool selected = (m_currentTab == tabs[i]);
        if (selected) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3f, 0.5f, 0.8f, 1.0f));
        }
        
        if (ImGui::Button(tabNames[i], ImVec2(60, 25))) {
            m_currentTab = tabs[i];
        }
        
        if (selected) {
            ImGui::PopStyleColor();
        }
    }
    ImGui::PopStyleVar();
}

void LibraryPanel::renderElementThumbnail(const ElementDefinition* elem, float size) {
    ImVec2 pos = ImGui::GetCursorScreenPos();
    
    // Background
    ImGui::GetWindowDrawList()->AddRectFilled(
        pos, ImVec2(pos.x + size, pos.y + size),
        IM_COL32(40, 40, 45, 255), 4.0f);
    
    // Thumbnail image (or placeholder)
    if (elem->thumbnailPath.empty()) {
        // Draw category icon placeholder
        ImU32 iconColor = getCategoryColor(elem->category);
        // ... draw simple icon based on category
    } else {
        // Draw actual thumbnail texture
        // ImGui::Image(...)
    }
    
    // Label
    ImGui::GetWindowDrawList()->AddText(
        ImVec2(pos.x + 4, pos.y + size - 16),
        IM_COL32(255, 255, 255, 255),
        elem->name.c_str());
    
    // Favorite star
    if (m_library.isFavorite(elem->id)) {
        ImGui::GetWindowDrawList()->AddText(
            ImVec2(pos.x + size - 16, pos.y + 2),
            IM_COL32(255, 215, 0, 255), "★");
    }
    
    // Interaction
    ImGui::SetCursorScreenPos(pos);
    ImGui::InvisibleButton(elem->id.c_str(), ImVec2(size, size));
    
    if (ImGui::IsItemClicked()) {
        m_selectedElement = elem;
    }
    
    // Start drag
    if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_SourceAllowNullID)) {
        m_dragging = true;
        m_draggedElement = elem;
        ImGui::SetDragDropPayload("ELEMENT_DEF", &elem, sizeof(ElementDefinition*));
        ImGui::Text("Dragging: %s", elem->name.c_str());
        ImGui::EndDragDropSource();
    }
    
    // Tooltip on hover
    if (ImGui::IsItemHovered()) {
        ImGui::BeginTooltip();
        ImGui::Text("%s", elem->name.c_str());
        if (!elem->description.empty()) {
            ImGui::TextWrapped("%s", elem->description.c_str());
        }
        ImGui::EndTooltip();
    }
    
    // Right-click context menu
    if (ImGui::BeginPopupContextItem()) {
        if (ImGui::MenuItem("Add to Favorites")) {
            m_library.addToFavorites(elem->id);
        }
        if (elem->source == ElementDefinition::Source::User) {
            if (ImGui::MenuItem("Edit")) { /* open editor */ }
            if (ImGui::MenuItem("Delete")) { m_library.removeUserElement(elem->id); }
        }
        if (!elem->datasheetUrl.empty() && ImGui::MenuItem("Open Datasheet")) {
            // Open URL in browser
            #ifdef PLATFORM_WINDOWS
            ShellExecuteA(NULL, "open", elem->datasheetUrl.c_str(), NULL, NULL, SW_SHOWNORMAL);
            #else
            std::string cmd = "xdg-open " + elem->datasheetUrl;
            system(cmd.c_str());
            #endif
        }
        ImGui::EndPopup();
    }
}

} // namespace opticsketch
```

### Shader Specifications

#### Application Initialization with Theme

```cpp
// src/main.cpp - Setup with Moonlight theme
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include "ui/theme.h"

int main() {
    // GLFW init
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    #ifdef PLATFORM_LINUX
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif
    
    GLFWwindow* window = glfwCreateWindow(1600, 900, "OpticSketch", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);  // VSync
    
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    
    // ImGui init
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;    // Enable docking
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;  // Multi-viewport (optional)
    
    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    // *** APPLY MOONLIGHT THEME ***
    opticsketch::SetupMoonlightTheme();
    opticsketch::SetupFonts();
    
    // Main loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        // Full-window dockspace
        ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
        
        // Your UI here...
        // libraryPanel.render();
        // viewport.render();
        // propertiesPanel.render();
        
        ImGui::Render();
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        glViewport(0, 0, w, h);
        glClearColor(0.05f, 0.05f, 0.06f, 1.0f);  // Match theme background
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        
        // Multi-viewport support
        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
            GLFWwindow* backup = glfwGetCurrentContext();
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
            glfwMakeContextCurrent(backup);
        }
        
        glfwSwapBuffers(window);
    }
    
    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}
```

#### Basic Element Shader
```glsl
// assets/shaders/basic.vert
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;

void main() {
    FragPos = vec3(uModel * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(uModel))) * aNormal;
    TexCoord = aTexCoord;
    gl_Position = uProjection * uView * vec4(FragPos, 1.0);
}
```

```glsl
// assets/shaders/basic.frag
#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

uniform vec3 uColor;
uniform vec3 uLightDir;
uniform float uAmbient;

void main() {
    vec3 norm = normalize(Normal);
    float diff = max(dot(norm, -uLightDir), 0.0);
    vec3 result = (uAmbient + diff) * uColor;
    FragColor = vec4(result, 1.0);
}
```

#### Beam Glow Shader
```glsl
// assets/shaders/beam.frag
#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform vec3 uBeamColor;
uniform float uGlowIntensity;
uniform float uCoreWidth;  // 0.0 - 1.0

void main() {
    float dist = abs(TexCoord.y - 0.5) * 2.0;  // 0 at center, 1 at edge
    
    // Core (bright center)
    float core = smoothstep(uCoreWidth, 0.0, dist);
    
    // Glow (soft falloff)
    float glow = exp(-dist * dist * 4.0) * uGlowIntensity;
    
    float alpha = core + glow;
    vec3 color = uBeamColor * (core * 2.0 + glow);
    
    FragColor = vec4(color, alpha);
}
```

#### Bloom Post-Process
```glsl
// assets/shaders/bloom.frag
#version 330 core
out vec4 FragColor;
in vec2 TexCoord;

uniform sampler2D uScene;
uniform sampler2D uBloomBlur;
uniform float uBloomStrength;
uniform float uExposure;

void main() {
    vec3 scene = texture(uScene, TexCoord).rgb;
    vec3 bloom = texture(uBloomBlur, TexCoord).rgb;
    
    vec3 result = scene + bloom * uBloomStrength;
    
    // Tone mapping
    result = vec3(1.0) - exp(-result * uExposure);
    
    FragColor = vec4(result, 1.0);
}
```

### Implementation Order

Follow this order for incremental development:

```
Phase 1 - Window & Rendering (Week 1-2)
├── 1. main.cpp - GLFW window + OpenGL context + ImGui init
├── 2. theme.cpp - Moonlight theme + fonts setup
├── 3. camera.cpp - Camera class with all 3 modes working
├── 4. shader.cpp - Shader loading/compilation utility
├── 5. renderer.cpp - Basic render loop with framebuffer
└── 6. viewport.cpp - ImGui viewport with camera controls

Phase 2 - Library & Elements (Week 3-4)  
├── 7. library_manager.cpp - Load .optelem files, search, filter
├── 8. element_base.cpp - Base class + Transform
├── 9. mesh_generator.cpp - Procedural meshes (lens, mirror, prism)
├── 10. Create 5 builtin .optelem files (laser, mirror, lens, BS, detector)
├── 11. library_panel.cpp - Tabs, grid view, search, drag & drop (Unreal-style)
├── 12. properties_panel.cpp - Element property editing
└── 13. project.cpp - Save/Load .optsk files

Phase 3 - Physics & Beams (Week 5-6)
├── 14. ray.cpp - Ray struct and basic operations
├── 15. ray_tracer.cpp - Intersection + reflection + refraction
├── 16. beam.cpp - Beam class (collection of rays)
├── 17. beam_renderer.cpp - Glow rendering for beams
├── 18. Manual beam mode - Click to draw beam segments
└── 19. Physics types per element (source, mirror, lens, etc.)

Phase 4 - Styles & Export (Week 7-8)
├── 20. style_base.cpp - Style abstraction
├── 21. presentation_style.cpp - Bloom, shadows, glow
├── 22. schematic_style.cpp - Clean vector look
├── 23. bloom.cpp - Post-process bloom pass
├── 24. png_exporter.cpp - Screenshot export
└── 25. svg_exporter.cpp - Vector export

Phase 5 - Library Expansion (Week 9-10)
├── 26. Create full builtin library (~50 elements)
├── 27. custom_element_wizard.cpp - UI for creating user elements
├── 28. Mesh import (OBJ, GLB, STL)
├── 29. Thumbnail generation system
├── 30. Favorites & recently used tracking
└── 31. Import/export user elements

Phase 6 - Vendor Integration (Week 11-12)
├── 32. vendor_import_wizard.cpp - UI for importing STEP files
├── 33. STEP to OBJ conversion helper (via FreeCAD script)
├── 34. Vendor preset configurations (Thorlabs, Newport, Edmund patterns)
├── 35. Auto-detect physics type from part number
├── 36. Datasheet URL integration (open in browser)
└── 37. Part number search (query vendor websites)
```

### Testing Checklist

For each phase, verify:

- [x] **Phase 1**: Window opens with Moonlight theme, fonts load, camera orbits, grid renders, drag-drop elements, gizmos, selection, save/load, PNG export, OBJ import, undo/redo, copy/paste, frame selected/all, GPU caching
- [x] **Phase 2**: Library panel with categories, drag-drop, search, multi-select, annotations, style editor, snap, keyboard shortcuts, modern fonts, smooth camera switching
- [x] **Phase 3**: Template library, element grouping, view presets, measurement tool, Gaussian beam propagation, TikZ/LaTeX export, JPEG/PDF export
- [x] **Phase 4**: Three render modes (Standard/Schematic/Presentation), ray tracer with Snell's law and auto-trace, focal point markers, glass/metal shaders, bloom/glow post-processing, SVG export, outliner multi-select
- [ ] **Phase 5**: Can create custom element, import OBJ mesh, element appears in user library
- [ ] **Phase 6**: Can import Thorlabs STEP file, physics type auto-detected, datasheet link opens in browser

### Library-Specific Tests

| Test | Expected Result |
|------|-----------------|
| Load builtin library | All .optelem files in assets/library/builtin/ loaded |
| Search "lens" | Returns all lens elements |
| Search "f=50" | Returns elements with 50mm focal length |
| Filter by category tab | Click "MIRROR" tab → only shows mirror elements |
| Vendor filter dropdown | Select "Thorlabs" → only Thorlabs elements shown |
| Drag element to viewport | Element instance created at drop position |
| Edit element parameter | Mesh updates, physics recalculated |
| Save project with elements | .optsk file contains element references |
| Load project on different OS | All elements load correctly |
| Add to favorites | Star icon appears, element in favorites section |
| Right-click context menu | Shows: Add to Favorites, Open Datasheet, Edit (user only) |
| Create custom element | Saved to user library, persists after restart |
| Import OBJ mesh | Mesh loads, bounds calculated, can assign physics |
| Import Thorlabs STEP | Part number recognized (LA1050-A → lens), focal length pre-filled |
| Grid size slider | Thumbnails resize from 50px to 150px smoothly |
| Preview panel | Shows 3D rotating preview of selected element |

### Cross-Platform Testing Matrix

| Feature | Linux (Ubuntu) | Windows 10/11 |
|---------|---------------|---------------|
| Window creation | ✓ X11/Wayland | ✓ Win32 |
| OpenGL 3.3 | ✓ Mesa/NVIDIA | ✓ Intel/NVIDIA/AMD |
| File dialogs | ✓ GTK3 | ✓ Native Win32 |
| High DPI | ✓ Test at 1x, 2x | ✓ Test at 100%, 150%, 200% |
| .optsk files | ✓ Load Windows-saved | ✓ Load Linux-saved |
| PNG export | ✓ | ✓ |
| SVG export | ✓ | ✓ |

### Distribution Strategy

**Linux:**
- AppImage (single portable file, no install needed)
- Flatpak (for software centers)
- .deb package (Debian/Ubuntu)
- Raw binary + assets folder (for power users)

**Windows:**
- Portable .zip (extract and run, no install)
- NSIS installer (optional, for less technical users)
- Assets bundled alongside .exe

**Project Files (.optsk):**
- JSON format ensures cross-platform compatibility
- Paths stored as relative when possible
- UTF-8 encoding enforced
- No platform-specific data

### Coding Conventions

Follow these conventions for consistency:

```cpp
// Naming
namespace opticsketch { }     // lowercase namespace
class MyClass { };            // PascalCase classes
void myFunction();            // camelCase functions
float myVariable;             // camelCase variables  
float m_memberVar;            // m_ prefix for private members
static float s_staticVar;     // s_ prefix for statics
const float MY_CONSTANT;      // UPPER_SNAKE for constants
ElementType::Laser            // PascalCase enum values

// File naming
my_class.cpp / my_class.h    // snake_case files

// Includes order
#include "my_class.h"         // 1. Own header (in .cpp)
#include <vector>             // 2. Standard library
#include <glm/glm.hpp>        // 3. Third party
#include "core/project.h"     // 4. Project headers

// Use
using json = nlohmann::json;  // OK for common types
using namespace std;          // NEVER

// Error handling
// Use std::optional for "might not exist"
// Use exceptions only for unrecoverable errors
// Return bool + out param for operations that can fail
```

### File Header Template

Every source file should start with:

```cpp
/**
 * OpticSketch - Optical Bench Diagram Editor
 * 
 * @file    filename.cpp
 * @brief   One line description
 * @license MIT
 */
```

### Common Pitfalls & Solutions

**STEP File Import (Vendor Models):**
```cpp
// STEP files are the standard format from Thorlabs, Newport, Edmund, etc.
// Options for loading STEP files:

// Option 1: OpenCASCADE (most complete, but heavy dependency ~200MB)
// - Full BREP support, accurate geometry
// - License: LGPL
// - Add to CMake: find_package(OpenCASCADE REQUIRED)

// Option 2: Mayo / gmio (lighter weight)
// - Good for simple parts
// - Convert STEP -> mesh at import time

// Option 3: Pre-convert offline
// - Use FreeCAD or Blender to convert STEP -> OBJ/GLB
// - Bundle converted meshes with element definitions
// - Recommended for builtin library to avoid runtime dependencies

// For user imports, recommend Option 3 workflow:
// 1. User converts STEP to OBJ using free tools (FreeCAD)
// 2. Import OBJ into OpticSketch
// 3. Or provide a simple converter script

// Simplified STEP -> mesh via external tool
bool convertStepToObj(const fs::path& stepFile, const fs::path& objOutput) {
    // Call FreeCAD in headless mode (if installed)
    std::string cmd = "freecadcmd -c \"import Part; import Mesh; "
                      "shape = Part.read('" + stepFile.string() + "'); "
                      "mesh = Mesh.Mesh(shape.tessellate(0.1)); "
                      "mesh.write('" + objOutput.string() + "')\"";
    return system(cmd.c_str()) == 0;
}
```

**Cross-Platform Path Handling:**
```cpp
// WRONG: Hardcoded separators
std::string path = "assets\\shaders\\basic.vert";

// RIGHT: Use std::filesystem (C++17)
#include <filesystem>
namespace fs = std::filesystem;

fs::path shaderPath = fs::path("assets") / "shaders" / "basic.vert";
std::string pathStr = shaderPath.string();  // Converts to platform-native separators

// For user documents folder
#ifdef PLATFORM_WINDOWS
    fs::path userDir = fs::path(getenv("USERPROFILE")) / "Documents" / "OpticSketch";
#else
    fs::path userDir = fs::path(getenv("HOME")) / "OpticSketch";
#endif
```

**Native File Dialogs (NFD):**
```cpp
#include <nfd.h>

// Open file dialog - works on both Linux (GTK) and Windows
bool openProjectDialog(std::string& outPath) {
    nfdchar_t* path = nullptr;
    nfdfilteritem_t filters[1] = { { "OpticSketch Project", "optsk" } };
    
    nfdresult_t result = NFD_OpenDialog(&path, filters, 1, nullptr);
    
    if (result == NFD_OKAY) {
        outPath = path;
        NFD_FreePath(path);
        return true;
    }
    return false;
}

// Save file dialog
bool saveProjectDialog(std::string& outPath) {
    nfdchar_t* path = nullptr;
    nfdfilteritem_t filters[1] = { { "OpticSketch Project", "optsk" } };
    
    nfdresult_t result = NFD_SaveDialog(&path, filters, 1, nullptr, "untitled.optsk");
    
    if (result == NFD_OKAY) {
        outPath = path;
        NFD_FreePath(path);
        return true;
    }
    return false;
}
```

**OpenGL Context Creation (GLFW):**
```cpp
// Request OpenGL 3.3 Core - works consistently on Linux and Windows
glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

// Linux Mesa drivers sometimes need this
#ifdef PLATFORM_LINUX
glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
```

**High DPI Handling:**
```cpp
// Get content scale for proper UI sizing
float xscale, yscale;
glfwGetWindowContentScale(window, &xscale, &yscale);

// Apply to ImGui
ImGuiIO& io = ImGui::GetIO();
io.FontGlobalScale = xscale;  // Or load font at scaled size

// For framebuffer size (important for rendering)
int fbWidth, fbHeight;
glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
glViewport(0, 0, fbWidth, fbHeight);  // Use framebuffer size, not window size
```

**ImGui + OpenGL Framebuffer:**
```cpp
// WRONG: Rendering ImGui to FBO breaks text
// RIGHT: Render scene to FBO, then composite in default framebuffer
glBindFramebuffer(GL_FRAMEBUFFER, sceneFBO);
renderScene();
glBindFramebuffer(GL_FRAMEBUFFER, 0);
renderQuadWithSceneTexture();  // Show scene in ImGui::Image()
ImGui::Render();               // ImGui renders to screen
```

**ImGui Docking Branch:**
```cpp
// Enable docking BEFORE creating context
ImGuiIO& io = ImGui::GetIO();
io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
```

**GLM Quaternion Rotation:**
```cpp
// Apply rotation to direction vector
glm::vec3 rotatedDir = glm::rotate(transform.rotation, glm::vec3(0,0,-1));

// Euler to quaternion (be careful with order!)
transform.rotation = glm::quat(glm::vec3(pitch, yaw, roll)); // radians
```

**Ray-Plane Intersection:**
```cpp
// For mirror reflection
float denom = glm::dot(ray.direction, planeNormal);
if (abs(denom) < 1e-6f) return false;  // parallel
float t = glm::dot(planePoint - ray.origin, planeNormal) / denom;
if (t < 0) return false;  // behind ray
hitPoint = ray.origin + t * ray.direction;
```

**Snell's Law Edge Cases:**
```cpp
// Total internal reflection check
float sinT2 = (n1/n2) * (n1/n2) * (1.0f - cosI*cosI);
if (sinT2 > 1.0f) {
    // Total internal reflection - reflect instead of refract
    return reflect(incident, normal);
}
```

---

*Document last updated: February 2025*
*Author: Leo*
*License: MIT*
