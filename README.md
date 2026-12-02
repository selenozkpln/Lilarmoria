# Lilarmoria – An Atmospheric Bookstore Experience

Lilarmoria is an immersive 3D bookstore built in Unreal Engine 5, where players can read in a peaceful setting and step into the worlds of books. The project combines environment design, dynamic lighting, visual effects and gameplay systems written in C++ to create a calm, story-driven experience.

**Status:** In development (September 2026 – present). This repository presents the current state of the project through screenshots and the original C++ source code.

![Entrance](Screenshots/01_entrance.png)

---

## Concept

On a rainy evening, the player steps into Lilarmoria, a quiet bookstore with a small café, warmly lit by lamps, candles and a fireplace. Lilora, the store's mysterious owner, welcomes the player and asks a few questions about the kind of story they are looking for. Based on the player's answers, she guides them to an untitled book waiting among the classics on the shelves.

When the player reaches for it, the book slides out of the shelf, turns towards the player and opens with a soft glow. It becomes a doorway into the world of a classic novel, where a flower arbour offers a place to read. After closing the book, the player returns to the bookstore and is free to stay a little longer, settling in at the café or in front of the fireplace with a book.

---

## Screenshots

### Environment

![Overview](Screenshots/02_overview.png)

| | |
|---|---|
| ![Fireplace](Screenshots/03_fireplace.png) | ![Armchair corner](Screenshots/04_armchair_corner.png) |
| ![Café](Screenshots/05_cafe.png) | ![Café counter](Screenshots/06_cafe_counter.png) |
| ![Piano corner](Screenshots/14_piano_corner.png) | ![Window seat](Screenshots/09_window_seat.png) |
| ![Desk](Screenshots/08_desk.png) | ![Reading corner](Screenshots/07_reading_corner.png) |

### Interaction

Players can sit on the seating in the store and stand up again using the **E** key. An on-screen prompt shows the available action for the object the player is looking at.

| | |
|---|---|
| ![Sit prompt](Screenshots/10_sit_prompt.png) | ![Stand up prompt](Screenshots/11_stand_up_prompt.png) |

### The untitled book

| Before | After |
|---|---|
| ![Closed book](Screenshots/12_book_closed.png) | ![Open book](Screenshots/13_book_open.png) |

---

## Development

### Environment and lighting
- Designed the layout of the bookstore and café, including furniture placement and decorative details in each area.
- Created night-time lighting with Lumen using floor lamps, wall sconces, Blueprint-driven flickering candles and a fireplace, set against a dark, rainy exterior.
- Built custom materials and material instances for glass, brass, ceramics, fabric and wood.
- Modelled architectural elements such as window frames and a glass pastry case using Modeling Mode.
- Added fire and candle effects with Niagara.

### Interaction system (C++)
- **`Interactable`:** A C++ interface implemented by every interactive object (`Interact`, `GetInteractionText`), usable from both C++ and Blueprints.
- **Player character:** A line trace from the camera detects the interactive object the player is looking at, and the **E** key (Enhanced Input) triggers the interaction.
- **`Seat`:** Handles sitting down and standing up by disabling movement, placing the player at a defined sit point and keeping the camera level.
- **`Book`:** Handles the book interaction in C++ and exposes a `BlueprintImplementableEvent`, which drives the opening animation (sliding out, turning, opening and glowing) in Blueprints.

### User interface
- Designed the on-screen interaction prompts (such as "Sit" and "Open") in UMG, using the Cormorant Garamond typeface to match the atmosphere of the store.

The original C++ source code is available in the [`Source`](Source) folder. `CharacterInteraction.cpp` contains only the interaction code added to the player character, since the rest of that class comes from the Unreal Engine First Person template.

---

## Technologies

Unreal Engine 5 · C++ · Blueprints · Lumen · Niagara · UMG · Enhanced Input · Git

---

## Roadmap

- [x] Bookstore and café environment
- [x] Lighting and atmosphere
- [x] C++ interaction system
- [x] Interaction prompt UI
- [x] Book opening animation
- [ ] Particle effects for the book opening (Niagara)
- [ ] Cinematic transition into the book (Sequencer)
- [ ] Flower arbour scene and return to the bookstore
- [ ] Character dialogue with Lilora and choice-based mechanics
- [ ] Music and ambient sound
- [ ] Gameplay video

---

## Credits

Environment design, layout, lighting, materials, Blueprints and all C++ code by **Selen Özkaplan**.

The project uses 3D models, textures and visual effects created by other artists and obtained from [Fab](https://www.fab.com). These assets are licensed for use in the project but may not be redistributed, so they are not included in this repository. Only the original source code and screenshots are shared here.

| Asset | Author |
|---|---|
| DetectiveOffice | Anatolii Umanets |
| Misc Props – UB Free Pack | UB |
| Advanced Glass Material Pack | UB |
| SICKA Moulding Set | SICKA |
| Free Furniture Pack | Next Level 3D |
| Armchair collection | MVIS |
| Furniture Sofa 14 | Chernisheff |
| Classic Tufted Armchair | MassGames |
| Velvet Ottoman | Fab Mancer |
| Set of two old wooden chairs | DinV Studio |
| Counter | Gorzi |
| Fireplace Low-poly | Max3d |
| Black Cherry Firewood Pieces 01 | Baldinoboy 3D |
| Mantle Clock | Jesus Lorenzo Fong-kee |
| DC Light Set | DC Assets |
| Candle VFX | Vefects |
| Perfect Fire VFX | Vefects |
| Desk Bell – Game-Ready 3D Model | waqasmxyz |
| Aged Alchemical Book (mid-poly) | LOLIPOP |
| Hourglass | prywid. |
| Random Paintings – Wall Decor Art – Vintage Pictures Vol.17 | Ghostbe Studio |
| Medieval Paintings Pack – Wall Art & Oil Portraits Vol.7 | Ghostbe Studio |
| Scarf in warm colours – 3D scan | TijerinArt |
| Dynamic Ivy Creation Pack | Project Nature |
| Stylized Home Plants FREE | DzenGame |
| DEMO Low Poly Flowers | Emilulz |
| Stylized Lupines | Enkarra3D |
| Vase Pack | powers28 |
| Home Interior | Olga Chekunova |
| Fabric Material Pack | JulioSillet |
| Modern Kitchen Clutter Pack | BarisSOYKOK |
| Tabletop Blender — Kitchen Appliance | David-SDUK |
| Retro Espresso Coffee Machine | lightyeager3d |
| Bialetti Moka Espresso Maker, 1933 | D86 |
| Honey jar | Vadim3dd |
| Coffee Jar | Eleanie |
| Coffee Menu | ZendeScan |
| Coffee Mug | kerolos mekhail |
| Coffee Mug – Realistic 3D Asset | Meshly |
| Cup of Coffee | Apofex |
| Christmas Hot Chocolate With Marshmallow Snowman | DavidHenson3d |
| Coffee Tray and Packet | PropHaus |
| Cafe Tableware | Guy in a Poncho |
| Cash register | Wnsz |
| Game Ready – Free Paper Goods | Saritasa |
| Chocolate Pastry, Tea Cake, Cutting Board | Quixel Megascans |
| Croissant | LUMI Studio |
| Chocolate Cupcake | Minimoku3D |
| Easter cake Free | Malovsky Store |
| Fruit Tart | Aumiella |
| Gingerbread Man | Nestaeric |
| Rich Chocolate Cream Pie | WonderFuel |
| Cormorant Garamond (typeface) | Christian Thalmann (Google Fonts, SIL Open Font License 1.1) |

Unreal Engine and the First Person template are provided by Epic Games.
