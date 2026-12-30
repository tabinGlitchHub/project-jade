# Title screen background: Rayquaza on a Pokémon globe

Hi Claude Design. Please draw a few versions of the background for the title screen of my Game Boy Advance
game, a personal hack of Pokémon Emerald called **Pokémon Jade Version**.

## The idea

Today the title screen shows a dark silhouette of Rayquaza coiled in a spiral, over a blue-green sky with clouds
drifting across it (`01_current_screen_x3.png`). The spiral looks as if it is wrapped around something round.
I'd like Rayquaza to **rest coiled on a globe of the Pokémon world**, as if it is lying on top of the planet.
Rayquaza lives high in the sky, in the ozone layer, so a view from the edge of space looking down on the world
fits well.

Please keep **Rayquaza's silhouette** as it is in `02_rayquaza_only_240x160.png`: the same dark body, the green
rings and the two white eyes. Draw the globe under and inside its coils so that the body looks wrapped around it.
You may move Rayquaza a few pixels, or let the globe cover parts of its body that would be behind the planet.

The globe can be shown in different ways, and I'd like to see a few:
- a world with islands and sea in the style of Hoenn (a coastline that suggests Hoenn is a bonus);
- the night side with a sunrise along its edge;
- a globe with a faint Poké Ball seam: a band around the middle and a ring where the button would be.

## What stays (do not change)

`03_foreground_keep_240x160.png` holds the parts drawn on top: the POKéMON logo, the JADE VERSION banner, PRESS
START (it blinks) and the copyright line. `04_layout_guide_x3.png` shows where they sit. The background must keep
them easy to read. The logo is yellow with a blue outline and the banner is silver and white, so keep the area
behind them free of busy bright yellow, white or blue detail.

## What the Game Boy Advance can do (please stay inside this)

- **Screen:** 240x160 pixels. All art is sharp pixel art at that size, with flat colours and no soft
  anti-aliasing. The x3 files are only for viewing.
- **Backdrop gradient:** one colour for each row of pixels, with any colours, 160 rows. This gives a smooth
  top-to-bottom gradient with no colour limit. Bands cannot be diagonal or radial. The rows may also change
  slowly over time (shifting or pulsing).
- **Globe layer (Rayquaza and the globe together):** one picture, **at most 15 colours plus see-through**.
  Rayquaza's rings keep their pulsing green, which the game animates. Large flat areas and repeated patterns
  are better than noise.
- **Effect layer (replaces the clouds):** one more full-screen picture, **at most 15 colours plus see-through**.
  It can scroll in any direction at any speed, wobble line by line (a wave or heat shimmer), cycle its colours
  (twinkle, flow, pulse), and be see-through over everything behind it at one strength for the whole layer
  (for example 40%).
- **Small moving objects:** up to about 30 small pieces (each up to 64x64, at most 15 colours) can move, blink or
  fade on their own. Use them for stars, sparkles or a shooting star.
- **Whole screen:** it can flash brighter or fade.
- **Not possible:** soft glows that use many colours, blur, rotating or scaling Rayquaza, or more than 15 colours
  in either layer.

## Backgrounds to try (one gradient per version)

1. **Edge of space:** black at the top, deep indigo, then a thin cyan line of atmosphere just above the globe.
2. **Jade dawn:** dark jade green at the top fading to mint, with a pale gold glow low on the horizon.
3. **Aurora night:** deep violet into teal, with green and pink aurora bands.
4. **Storm sky:** slate grey into stormy purple; the screen flashes now and then with lightning.
5. **Sunset over Hoenn:** magenta into orange, with the globe's night side dark against it.
6. **Ozone blue:** a clean, bright sky blue into white haze, closest to the current mood.

## Effects to try instead of the clouds

- Twinkling stars and the odd shooting star (small objects plus colour cycling).
- Aurora ribbons that wave slowly (effect layer with a line-by-line wave).
- A thin glowing ring of atmosphere around the globe that pulses (colour cycling).
- The globe's surface drifting sideways as if the world turns under Rayquaza (effect layer scrolling).
- Jade sparkles rising slowly (small objects).
- Soft light rays behind the globe, see-through over the gradient.
- High, thin clouds as one see-through band that scrolls, if a version still wants clouds.

Mix them freely. Each version needs one gradient and one or two effects.

## Please deliver

Make **6 versions**, each pairing a background, a globe style and an effect, and one more of your own choice if you
like. Put them in one zip with a folder per version (`v1_edge_of_space/` and so on), each holding:

- `mock_x3.png`: the whole screen at 3x, with `03_foreground_keep` on top, as it would look in one still frame.
- `backdrop_1x160.png`: the gradient as a 1-pixel-wide strip of 160 rows.
- `globe_layer_240x160.png`: Rayquaza and the globe at native size, see-through outside, at most 15 colours.
- `effect_layer_240x160.png`, and/or a few small object PNGs (`star.png`, ...), at native size.
- `notes.md`: how it moves (pixels per second and direction for scrolling, how strongly it is see-through, which
  colours cycle and how fast, when objects appear).

Also include `overview.png` showing all the mocks side by side. You don't need to cut tiles or build tilemaps:
I convert the native-size PNGs for the game myself.
