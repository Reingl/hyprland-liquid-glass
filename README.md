# Hyprland Liquid Glass

LiquidGlass is a Hyprland plugin that renders a per-window liquid glass material. It samples the framebuffer behind each window, applies a small blur, then uses a ShojiWM-style rounded SDF shader with edge-focused radial distortion, visible color dispersion, and a simple multiplicative tint.

The effect is rendered as a window decoration under normal client surfaces and as a render-pass element under selected layer-shell surfaces. The plugin also lowers managed window alpha slightly so normal opaque apps can show the material without requiring app-specific transparency.

![LiquidGlass preview](assets/preview.png)

## Requirements

- Hyprland with plugin support
- Hyprland headers matching the running compositor
- `pkg-config`
- C++23 compiler
- `make`

Hyprland plugins are ABI-sensitive. Rebuild this plugin whenever Hyprland updates.

## Install With Hyprpm

```bash
hyprpm add https://github.com/0xdilo/hyprland-liquid-glass
hyprpm enable liquidglass
hyprpm reload
```

## Manual Build

```bash
make
hyprctl plugin load "$PWD/liquidglass.so"
```

For a persistent manual load, load the plugin at startup from your Lua config
(`~/.config/hypr/hyprland.lua` or any file you `require`):

```lua
hl.on("hyprland.start", function()
    hl.exec_cmd("hyprctl plugin load /absolute/path/to/liquidglass.so")
end)
```

When installed through `hyprpm`, you do not need this. Enabled plugins are loaded
by `hyprpm reload`; add `hl.exec_cmd("hyprpm reload")` inside the same
`hl.on("hyprland.start", ...)` block to load them on every login.

## Config

> Hyprland 0.55+ uses Lua configuration (`hyprland.lua`); the old `hyprlang`
> `.conf` syntax is deprecated. The block below goes into any Lua config file
> you load, e.g. `~/.config/hypr/custom/general.lua`.

All options live under `plugin.liquidglass` in an `hl.config` call. This is the
same mechanism plugins like `dynamic_cursors` use: the plugin registers
`plugin:liquidglass:*` config values, and Lua sets them through the nested
`plugin` table.

```lua
hl.config({
    plugin = {
        liquidglass = {
            enabled = 1,

            -- Optional. No applications are excluded by default.
            -- Legacy class-only exclusions. Prefer the no-liquidglass tag below.
            exclude_classes = "mpv,helium",
            layer_namespaces = "quickshell",

            window_opacity = 0.90,
            layer_opacity = 1.0,
            layer_corner_radius = 12,
            glass_opacity = 0.78,

            blur_strength = 0.32,
            blur_iterations = 2,

            refraction_strength = 1.15,
            chromatic_aberration = 0.90,
            lens_distortion = 1.15,

            fresnel_strength = 0.46,
            specular_strength = 0.38,
            edge_thickness = 0.040,

            -- RRGGBBAA (integer literal, alpha 00 disables tint)
            tint_color = 0xb8d8ff00,

            brightness = 0.88,
            contrast = 1.16,
            saturation = 1.14,
            vibrancy = 0.32,
            adaptive_dim = 0.32,
            adaptive_boost = 0.10,
        },
    },
})
```

For flexible exclusions, use normal Hyprland Lua window rules to apply the `no-liquidglass` tag. This supports every property Hyprland can match, including class, title, workspace, fullscreen state, and existing tags:

```lua
hl.window_rule({
    match = { class = "helium" },
    tag = "+no-liquidglass",
})
```

Both dynamic tags created by window rules and static tags applied with `hl.dsp.window.tag()` are honored immediately. The `exclude_classes` option remains available for compatibility with existing configurations.

A few Lua specifics versus the old `.conf` syntax: every value is followed by a
comma, strings are quoted, comments use `--`, and `enabled`/`tint_color` stay
plain integers (`1` and `0x…`, not `true`) because the plugin registers them as
integer config values.

For a stronger, more visible setup, use the checked-in [evident preset](presets/evident.lua) (legacy `.conf` form in [evident.conf](presets/evident.conf)). It keeps the stable compositor path and makes the material easier to see with thicker refractive edges, stronger lensing, brighter specular highlights, and slightly more managed-window transparency.

The default values are calibrated to ShojiWM's liquid glass shader: `blur_strength = 0.32` maps to roughly a radius-2 blur, `edge_thickness = 0.040` maps to a distortion depth near `0.2`, `refraction_strength` and `lens_distortion` combine to a distortion strength near `0.15`, `chromatic_aberration = 0.90` maps to about a 3 px edge color split, and `brightness = 0.88` maps to ShojiWM's `glass_tint = 0.9`. Refraction and dispersion follow the rounded surface normal, while the material controls add restrained edge lighting and adaptive color depth without extra texture samples.

## Layer Shell Surfaces

Layer-shell clients such as Quickshell bars, launchers, notifications, and panels are not normal windows, so LiquidGlass renders them through a separate layer pass. Only namespaces listed in `layer_namespaces` receive the material. The default is `quickshell`.

Fullscreen layer-shell overlays are skipped by the LiquidGlass pass. Many launchers use one transparent fullscreen layer and draw the visible panel inside it; rendering a compositor-sized LiquidGlass rectangle behind that layer causes flashes or glass in empty screen areas. The plugin still disables Hyprland's native layer blur on matched fullscreen overlays so transparent click-catcher layers do not blur the whole monitor.

Keep the layer's own background transparent enough for the backing material to show. You can keep the layer rules below; LiquidGlass disables Hyprland's layer blur for matched layers, then adds its sampled blur only to matched layers that are not fullscreen overlays:

```lua
hl.layer_rule({ match = { namespace = "quickshell" }, blur = true })
hl.layer_rule({ match = { namespace = "quickshell" }, blur_popups = true })
hl.layer_rule({ match = { namespace = "quickshell" }, ignore_alpha = 0.08 })
hl.layer_rule({ match = { namespace = "quickshell" }, xray = false })
```

Set the panel background alpha low enough for the compositor material to show through; values around `0.55` to `0.70` usually make the sampled material visible without washing out the panel content. Keep `xray` off if you want the sampled material to use other windows behind the layer instead of mostly wallpaper.

### Options

| Option | Default | Notes |
| --- | ---: | --- |
| `enabled` | `0` | Enables or disables the plugin effect. It starts disabled so configuration can be applied before the first rendered frame. |
| `exclude_classes` | empty | Legacy comma-separated window classes to leave untouched. Matching is case-insensitive and checks current and initial class. Prefer the `no-liquidglass` window tag for new configurations. |
| `layer_namespaces` | `quickshell` | Comma-separated layer-shell namespaces that should receive the material. Matching is case-insensitive. |
| `window_opacity` | `0.90` | Alpha applied to managed window surfaces so the glass backing can show through. Set to `1.0` to avoid forcing opacity. |
| `layer_opacity` | `1.0` | Alpha applied to matched layer-shell surfaces. Lower this only if a layer is fully opaque and you want the backing material to show through. |
| `layer_corner_radius` | `12` | Corner radius used for matched layer-shell glass rectangles, in layout pixels. |
| `glass_opacity` | `0.78` | Strength of the rendered glass backing. This value is calibrated as the Shoji-style full-strength pass. |
| `blur_strength` | `0.32` | Radius multiplier for the sampled background blur. The default maps to roughly radius 2. |
| `blur_iterations` | `2` | Number of horizontal/vertical blur passes. Higher values cost more GPU time. |
| `refraction_strength` | `1.15` | Multiplier for Shoji-style edge distortion. |
| `chromatic_aberration` | `0.90` | Multiplier for the Shoji-style 3 px edge color split. |
| `lens_distortion` | `1.15` | Multiplier for surface-normal edge lensing. |
| `fresnel_strength` | `0.46` | Strength of the soft refractive rim light. |
| `specular_strength` | `0.38` | Strength of the directional edge highlight and opposing edge shade. |
| `edge_thickness` | `0.040` | Distortion falloff multiplier. The default maps to ShojiWM's `distortion_depth = 0.2`. |
| `tint_color` | `0xb8d8ff00` | Glass tint as `RRGGBBAA`. Alpha `00` disables tint. |
| `brightness` | `0.88` | Multiplicative glass tint. The default maps to ShojiWM's `glass_tint = 0.9`. |
| `contrast` | `1.16` | Contrast applied to the sampled material. |
| `saturation` | `1.14` | Color saturation applied to the sampled material. |
| `vibrancy` | `0.32` | Selective saturation boost for muted sampled colors. |
| `adaptive_dim` | `0.32` | Gently controls bright sampled areas to preserve glass detail. |
| `adaptive_boost` | `0.10` | Gently lifts dark sampled areas to preserve glass detail. |

## Performance Notes

LiquidGlass renders only around windows that use the material. It samples a padded region behind each affected window, blurs that sample in an offscreen framebuffer, and composites the final glass pass back into the current render pass.

Sample and temporary blur framebuffers are retained per surface, avoiding GPU reallocations when differently sized windows render in the same frame. Gaussian weights are normalized on the CPU and uploaded once per blur draw instead of evaluating exponentials for every fragment. Damage is propagated from the sampled background to the affected glass surface only when those regions intersect.

For lower GPU cost, reduce `blur_iterations`, `blur_strength`, or `glass_opacity`. For a subtler effect on opaque apps, increase `window_opacity`.

## Development

```bash
make check
hyprctl plugin unload "$PWD/liquidglass.so"
hyprctl plugin load "$PWD/liquidglass.so"
```

Check Hyprland config errors after changing options:

```bash
hyprctl configerrors
```

## License

MIT
