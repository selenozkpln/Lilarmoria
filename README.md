# Lilarmoria – An Atmospheric Bookstore Experience

Lilarmoria is an immersive 3D bookstore built in Unreal Engine 5, where players can read in a peaceful setting and step into the worlds of books. The project combines environment design, dynamic lighting, visual effects, sound and gameplay systems written in C++ to create a calm, story-driven experience.

**Status:** Playable demo completed in December 2026. Development continues (September 2026 – present). This repository presents the project through a video, screenshots and the original C++ source code.

<h3 align="center"><a href="https://youtu.be/wpVC5gSsGe4">▶ Watch the demo video</a></h3>

<p align="center">
  <a href="https://youtu.be/wpVC5gSsGe4"><img src="Screenshots/00_thumbnail.jpg" alt="Lilarmoria demo video" width="640"></a>
</p>


---

## The Idea

When I read, I feel like the pages fade and the story takes their place. Inspired by that feeling, I wanted to design a warm bookstore where people can escape whenever they need to.

On a rainy evening, the player steps into Lilarmoria, a quiet bookstore lit by lamps, candles and a fireplace. Ringing the bell calls its keeper Lilora, who asks a few questions and leads them to an untitled book. Opening it reveals a world inspired by classic novels, a historical love story set in an autumn garden at sunset. After closing the book, they return to the bookstore and can stay as long as they wish.

**Controls:** WASD to move, mouse to look around, E to interact, M to turn the music on and off.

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

### Lilora and the dialogue

| | |
|---|---|
| ![Dialogue](Screenshots/15_dialogue.png) | ![Choices](Screenshots/16_choices.png) |

### Interaction

Players can sit on the seating in the store and stand up again using the **E** key. An on-screen prompt shows the available action for the object the player is looking at, and fades out while the player is seated.

| | |
|---|---|
| ![Sit prompt](Screenshots/10_sit_prompt.png) | ![Stand up prompt](Screenshots/11_stand_up_prompt.png) |

### The untitled book

| Before | After |
|---|---|
| ![Closed book](Screenshots/12_book_closed.png) | ![Open book](Screenshots/13_book_open.png) |

### The book world

![Book world](Screenshots/17_book_world.png)

---

## Development

### Environment and lighting
- Started with a blockout to plan the bookstore's layout, player movement and camera views.
- Designed the layout of the bookstore and café, arranging shelves, furniture and props to guide visitors toward the reading areas, then refined it through playtesting.
- Selected assets from Fab and Quixel Megascans and adjusted their materials, scale and colors for an atmospheric style.
- Created night-time lighting with Lumen using floor lamps, wall sconces, Blueprint-driven flickering candles and a fireplace, set against a dark, rainy exterior.
- Built custom materials and material instances for glass, brass, ceramics, fabric and wood.
- Built the windows in Modeling Mode, from the wall openings to the frames and grids, along with the café display case.
- Created custom Niagara effects for the rain outside and the golden dust that rises when the book opens.

### Book world
- Built a sunset garden with a sculpted landscape, a lake made with the Water plugin, autumn trees painted with the Foliage tool, reeds, water lilies and flowers around a temple.
- Framed the view from the temple towards a manor across the lake and limited the camera rotation to keep the composition.

### Interaction system (C++)
- **`Interactable`:** A C++ interface implemented by every interactive object (`Interact`, `GetInteractionText`), usable from both C++ and Blueprints.
- **Player character:** A line trace from the camera detects the interactive object the player is looking at, and the **E** key (Enhanced Input) triggers the interaction.
- **`Seat`:** Handles sitting down and standing up by disabling movement, placing the player at a defined sit point and keeping the camera level.
- **`Book`:** Handles the book interaction in C++ and exposes a `BlueprintImplementableEvent`, which drives the opening animation (sliding out, turning, opening, glowing and golden dust) in Blueprints.
- **`Door`:** Opens the entrance door and starts the intro cinematic when the player steps inside.
- **`BookSeat`:** A child class of `Seat` for the book world. It keeps the screen black while the level loads, fades in, seats the player automatically, limits how far the camera can turn and returns the player to the bookstore when they close the book.

### Dialogue and choices (Blueprints and UMG)
- Built a visual-novel style dialogue screen in UMG, triggered by ringing the desk bell.
- Lilora's portrait changes between seven expressions, each line is revealed from left to right and the choice buttons appear one after another.
- A step-based Blueprint script controls the conversation. The player's answers change Lilora's replies and the final choice decides which book world is waiting.
- Wrote the dialogue for Lilora.

### Cinematics
- Created a cinematic intro in Sequencer with six Cine Cameras that slowly tours the bookstore.
- An Event Track reveals the title "Lilarmoria" at the end of the cinematic.

### Sound and music
- Added background music for each world, rain and fireplace ambience, and sounds for the door, the desk bell, the book and its magic.
- Music rises with the intro, softens during exploration, fades when the book opens and returns gently after the player comes back.
- Rain and fire sounds fade with distance, and a piano melody plays when the player sits at the piano.
- The music can be turned on and off at any time with the **M** key.

### User interface
- Designed the on-screen interaction prompts (such as "Sit" and "Open") and the dialogue screen in UMG, using the Cormorant Garamond typeface to match the atmosphere of the store.

The original C++ source code is available in the [`Source`](Source) folder. `CharacterInteraction.cpp` contains only the interaction code added to the player character, since the rest of that class comes from the Unreal Engine First Person template.

---

## Outcome

Lilarmoria has grown from an idea in my imagination into a playable experience that captures the feeling I first wanted to create. Building it from scratch meant exploring many areas of Unreal Engine and approaching technical challenges by trying alternatives, testing solutions and adapting them to the project. Most importantly, it brought my artistic side and technical skills together for the first time. The next step is to develop new book worlds for the remaining choices in Lilora's dialogue.

---

## Technologies

Unreal Engine 5 · C++ · Blueprints · Lumen · Niagara · UMG · Sequencer · Enhanced Input · Water · Foliage · Git

---

## Credits

Environment design, layout, lighting, materials, Blueprints, all C++ code, the dialogue and the video by **Selen Özkaplan**.

The project uses 3D models, textures and visual effects created by other artists and obtained from [Fab](https://www.fab.com). Assets marked CC BY 4.0 are used under the [Creative Commons Attribution 4.0](https://creativecommons.org/licenses/by/4.0/) license and link to their Fab page. Some of them were adjusted in material, scale or color for the project. The other assets are used under the Fab Standard License. Third-party assets are not included in this repository. Only the original source code and screenshots are shared here.

### Bookstore

| Asset | Author |
|---|---|
| DetectiveOffice | Anatolii Umanets |
| Misc Props – UB Free Pack | UB |
| Advanced Glass Material Pack | UB |
| [SICKA Moulding Set](https://www.fab.com/listings/06a18d91-f9d9-4d12-9300-6148f7185f5e) | SICKA (CC BY 4.0) |
| Free Furniture Pack | Next Level 3D |
| Armchair collection | MVIS |
| Furniture Sofa 14 | Chernisheff |
| Classic Tufted Armchair | MassGames |
| Velvet Ottoman | Fab Mancer |
| Set of two old wooden chairs | DinV Studio |
| [Counter](https://www.fab.com/listings/eac5ee3a-2e31-4889-852a-a31317da2e17) | Gorzi (CC BY 4.0) |
| Fireplace Low-poly | Max3d |
| Black Cherry Firewood Pieces 01 | Baldinoboy 3D |
| [Mantle Clock](https://www.fab.com/listings/ddfa18fb-b959-41bf-8c03-55ece1b60431) | Jesus Lorenzo Fong-kee (CC BY 4.0) |
| DC Light Set | DC Assets |
| Candle VFX | Vefects |
| Perfect Fire VFX | Vefects |
| [Interactive Entrance Door with Stained Glass – SonuDoor (PBR)](https://www.fab.com/listings/e51979c4-0a9f-410d-9722-4af9e73bb936) | Francesco Coldesina (CC BY 4.0) |
| Desk Bell – Game-Ready 3D Model | waqasmxyz |
| [Aged Alchemical Book (mid-poly)](https://www.fab.com/listings/708bbcdb-276d-4d35-8083-eb86519ae85f) | LOLIPOP (CC BY 4.0) |
| Hourglass | prywid. |
| Random Paintings – Wall Decor Art – Vintage Pictures Vol.17 | Ghostbe Studio |
| Medieval Paintings Pack – Wall Art & Oil Portraits Vol.7 | Ghostbe Studio |
| [Scarf in warm colours – 3D scan](https://www.fab.com/listings/03ce6522-7cd6-4a28-a421-1bace8b8be75) | TijerinArt (CC BY 4.0) |
| Dynamic Ivy Creation Pack | Project Nature |
| Stylized Home Plants FREE | DzenGame |
| DEMO Low Poly Flowers | Emilulz |
| [Stylized Lupines](https://www.fab.com/listings/a40ee12a-44f8-4553-bcb2-e01f34c8ce81) | Enkarra3D (CC BY 4.0) |
| Vase Pack | powers28 |
| Home Interior | Olga Chekunova |
| Fabric Material Pack | JulioSillet |
| [Modern Kitchen Clutter Pack](https://www.fab.com/listings/3f12749a-81d3-4b16-a74a-51a747b2b701) | BarisSOYKOK (CC BY 4.0) |
| [Tabletop Blender — Kitchen Appliance](https://www.fab.com/listings/5697503d-6010-4a3e-8e50-dfabcef89c4f) | David-SDUK (CC BY 4.0) |
| [Retro Espresso Coffee Machine](https://www.fab.com/listings/818d307f-ddb8-42db-abca-4622febacfd4) | lightyeager3d (CC BY 4.0) |
| [Bialetti Moka Espresso Maker, 1933](https://www.fab.com/listings/e66aa36a-9c9d-4bd8-9c65-8252a43fe44b) | D86 (CC BY 4.0) |
| Honey jar | Vadim3dd |
| Coffee Jar | Eleanie |
| Coffee Menu | ZendeScan |
| Coffee Mug | kerolos mekhail |
| Coffee Mug – Realistic 3D Asset | Meshly |
| [Cup of Coffee](https://www.fab.com/listings/68e64b32-3084-496a-ab9f-99dc2ac26a10) | Apofex (CC BY 4.0) |
| [Christmas Hot Chocolate With Marshmallow Snowman](https://www.fab.com/listings/145602ff-8949-4fd8-a8d7-75a110e18c3d) | DavidHenson3d (CC BY 4.0) |
| Coffee Tray and Packet | PropHaus |
| Cafe Tableware | Guy in a Poncho |
| [Cash register](https://www.fab.com/listings/6ac6b752-88c5-42e9-88ce-2c0ee9e839e9) | Wnsz (CC BY 4.0) |
| [Game Ready – Free Paper Goods](https://www.fab.com/listings/c1bb3544-02aa-4f85-b299-bda8766b4d0a) | Saritasa (CC BY 4.0) |
| Chocolate Pastry, Tea Cake, Cutting Board | Quixel Megascans |
| Croissant | LUMI Studio |
| [Chocolate Cupcake](https://www.fab.com/listings/6815a9cb-78d4-42f5-b7df-828890eb91b3) | Minimoku3D (CC BY 4.0) |
| [Easter cake Free](https://www.fab.com/listings/f3fa94f9-2797-48f9-b60e-11d816a8cf0b) | Malovsky Store (CC BY 4.0) |
| [Fruit Tart](https://www.fab.com/listings/5fe95454-71f8-4f86-a4ef-df7ba8511c3a) | Aumiella (CC BY 4.0) |
| Gingerbread Man | Nestaeric |
| Rich Chocolate Cream Pie | WonderFuel |

### Book world

| Asset | Author |
|---|---|
| [Ancient Greek Temple](https://www.fab.com/listings/f1339798-76b8-4202-9e8d-3640ca6db78b) | FOXYSCA (CC BY 4.0) |
| [Mirwart Castle](https://www.fab.com/listings/4a9a110d-ccd8-4b6a-90f0-86b7e32a03d9) | 33333DDDDDDDDD (CC BY 4.0) |
| Urban European Park Bench Stone Medium 01 | Quixel Megascans |
| Norway Maple | Quixel Megascans |
| Temperate Vegetation: Optimized Grass Library | Project Nature |
| Wild Grass, Fallen Autumn Leaves | Quixel Megascans |
| [Turtle Garden Statue](https://www.fab.com/listings/59c7eb96-740c-4eaf-a53f-e00bafd83517) | Larry (CC BY 4.0) |
| Rembrandt Water Lily | Quixel Megascans |
| Mossy Log | Quixel Megascans |
| Rounded Cobble | Quixel Megascans |
| Broom Creeper | Quixel Megascans |
| Rocky Forest Path | Quixel Megascans |

### Music and sound

| Sound | Author | Notes |
|---|---|---|
| Wings in the Garden – Ethereal Nature Instrumental | MoonpetalMedia | Created or modified with AI |
| Violins In The Mist | MeditativeTiger | |
| Sad Piano Love Story | EKVelika (Freesound) | |
| Rain sound | boons_freak | |
| Fireplace Loop Original Noise | King_of_The_Christmas | Shortened |
| Calm Nature Sounds | Alex_Jauk | Edited |
| Close door sound | hasin2004 | Trimmed |
| Service bell ring | freesound_community | Trimmed |
| Book Opening | Soumages | Created or modified with AI, edited |
| Ambient Magic Wash | humordome | Edited |

All music and sound effects are from [Pixabay](https://pixabay.com) and used under the Pixabay Content License. "Created or modified with AI" means the track is marked this way by Pixabay.

### Typefaces

| Typeface | Author |
|---|---|
| Cormorant Garamond | Christian Thalmann (Google Fonts, SIL Open Font License 1.1) |
| Mea Culpa | Robert Leuschke (Google Fonts, SIL Open Font License 1.1) |

### Other

- Lilora's illustrations were created with ChatGPT and art-directed by me.
- The video was edited with CapCut.
- Unreal Engine, the First Person template and the Water plugin are provided by Epic Games.
