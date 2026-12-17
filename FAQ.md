# Frequently asked questions

See the [README](README.md) for downloads, build instructions and basic controls.

- [About the game](#about-the-game)
- [Playing](#playing)
- [The wilderness](#the-wilderness)
- [Technical questions](#technical-questions)

## About the game

### What does "Iter Vehemens ad Necem" mean?

It's Latin and means "Violent Road to Death". For most players, that's a perfect
description of the typical game.

### Why can't I make multiple saves, and why is my save deleted when I die?

Like the creators of other roguelikes, we think this makes the game much more
exciting, since you must take full responsibility for your actions. You have
only one chance to live or die.

Reloading is fine in games that stay the same every time, where replaying
everything in exactly the same way would be annoying. IVAN has a multitude of
random areas and events. The fun is in trying again and again in an ever-changing
environment, meeting stranger and more complex situations and getting better at
tackling them.

### Can't you reconsider your opinion about saving and loading?

No. There are two things we swore never to do when starting the project:
discarding permadeath and making IVAN a 3D action game. Don't bother us about
this question anymore.

### Not even as an "easy" game option? Pretty please?

Shut up.

## Playing

### What do AStr, Dex, Agi and the rest mean in the right sidebar?

| Label | Meaning | Effect |
| --- | --- | --- |
| AStr | Arm strength | Increases the damage you inflict |
| LStr | Leg strength | Increases carrying capacity and kicking damage |
| Dex | Dexterity | Increases accuracy and hit speed |
| Agi | Agility | Increases movement speed and your ability to dodge |
| End | Endurance | Increases maximum health and healing rate |
| Per | Perception | Increases sight range and accuracy |
| Int | Intelligence | Increases your ability to read and use magic |
| Wis | Wisdom | Increases your ability to deal with gods |
| Cha | Charisma | Improves your ability to negotiate and make deals |
| Siz | Size (height in cm) | Makes you easier to hit |
| HP | Hit points | Current and maximum total for all your body parts |
| Gold | Money | |
| Day, Time | Time passed in the game world | |
| Turn | Number of turns you have used | |

If an attribute shows two numbers, the first includes bonuses and penalties from
equipment and temporary effects, and the second is the base value. With no net
bonus or penalty, only one number is shown.

An attribute turns yellow for a short while after it increases, and red after it
decreases.

### I had 20 HP left, but I still died. Is this a bug?

No. The sidebar shows the total for your whole body, but in human form you die
as soon as your head, torso or groin reaches 0 HP.

### I just lost a leg. How do I get it back?

Certain gods, potions and special characters may help you.

### Why do I always miss spiders with my trusty iron mace?

A mace is far too big for hitting small creatures. Do you really kill spiders
with such enormous objects in real life?

### What do marks like L++ and C- mean in the pray menu?

They show a god's alignment: L is Law, N is Neutral and C is Chaos. The signs
show finer differences. From most lawful to most chaotic, the scale is:

`L++` `L+` `L` `L-` `N+` `N=` `N-` `C+` `C` `C-` `C--`

For example, Valpurus (`L++`) is extremely lawful, while Sophos (`L-`) is lawful
but leans a bit towards neutrality.

### How is the score calculated?

Your kills and your pets' kills are added together. Each type of monster is then
worth:

    sqrt(D / 0.05) * A * A / 100

- `D` is the total danger rating of the monsters of that type killed. More
  kills and more dangerous individuals both raise it.
- `A` is the sum of the attributes of a typical monster of that type.

Your score is the sum over all types. Because of the square root, killing many
different monsters pays better than killing the same one repeatedly.

Winning multiplies the score by 2, 3, 4 or 5, depending on the type of victory.
Quitting multiplies it by 0.75, you coward.

### Why does time pass so fast in the game?

Who said that a day is as long in IVAN's world as on Earth?

## The wilderness

### What happens when I press `>` on a world-map tile with no town or cave?

You enter a local area matching the terrain of that tile: jungle, forest, steppe,
desert, tundra, glacier or open sea. To leave, walk off any edge of the area and
confirm. You return to the same world-map tile. Wildlife is hostile, so be
careful.

### Do wilderness areas change between visits?

Each area is generated on your first visit and then kept for the rest of the
game. Changed terrain, dropped items, corpses and surviving wildlife will still
be there when you return. Killed wildlife is not replaced.

### What are the different areas like?

- **Forests** are broad, uneven stands of trees with clearings.
- **Jungles** have dense foliage that blocks your view and thickets you cannot
  walk through.
- **Open sea** has no islands, and you can only enter sea tiles that your
  character can actually reach.

Each area has its own changing weather. Expect rain in jungles, leafy forests and
at sea, snow in evergreen forests, tundra and glaciers, and mostly dry weather in
steppes and deserts.

## Technical questions

### Why can't I load my old save?

Saves only work with builds that use the same save format. In particular, saves
in format 120 or earlier, from before the current wilderness, cannot be loaded.
You need to start a new game or use the build that made the save.

### How do I enable wizard (cheat) mode?

Release builds don't include it. [Build the game yourself](README.md#build-from-source)
with `-DIVAN_WIZARD=ON`, or use the `dev` preset, which already enables it. For
DOS, add `WIZARD=1` to the `make` command. Then press `X` in the game.

### On DOS, I get "Load error: no DPMI - Get csdpmi*b.zip". What should I do?

The game needs a DPMI server. The DOS release includes one, `CWSDPMI.EXE`: keep
it in the same folder as `IVAN.EXE`. If it is missing, copy it from the `bin`
folder of `csdpmi7b.zip`, which you can download from
[its author's site](https://sandmann.dotster.com/cwsdpmi/csdpmi7b.zip) or from
these DJGPP mirrors:
[FU Berlin](https://ftp.fu-berlin.de/pc/languages/djgpp/current/v2misc/csdpmi7b.zip),
[UK Mirror Service](https://www.mirrorservice.org/sites/ftp.delorie.com/pub/djgpp/current/v2misc/csdpmi7b.zip).

### I found a bug or have a great idea. What should I do?

Open an issue in the [issue tracker](https://github.com/szymor/ivan/issues).
If you are the first to report a bug or to suggest a non-trivial feature that we
implement, we will credit you in [AUTHORS](AUTHORS). Tell us the name you want
to be credited by.
