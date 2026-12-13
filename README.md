# My Hunter - Duck Hunt, but better
![Screenshot of the title screen](assets/images/myhunter_title_screen.png)\
Welcome in **My Hunter**! This game is a reproduction of the game **Duck Hunt** from the NES, in C!\
You'll find the classic game, but also some **new ways to play**!
## Gamemodes
### Classic
![Screenshot of the classic mode](assets/images/myhunter_classic.png)\
The *Classic* mode is an almost perfect reproduction of the first gamemode of the original game.
Shoot at ducks and try to gain the most points with only 3 bullets!\
The only addition is the red flash when shooting at a duck.\
Duck types:
- black duck
  * **500 points**
  * 1 life
  * speed (round 1): 522 to 679px/s if normal, 670 to 872px/s if fast
  * chances of appearance:
    + round 1: 65%
    + round 2: 50%
    + round 3: 35%
    + round 4: 20%
    + round 5: 10%
- blue duck
  * **500 points** if normal, **1000 points** if fast
  * 1 life
  * speed (round 1): 678 to 835px/s if normal, 872 to 1073px/s if fast
  * chances of appearance:
    + round 1: 35%
    + round 2: 30%
    + round 3: 40%
    + round 4: 40%
    + round 5: 45%
- red duck
  * **1500 points**
  * 1 life
  * speed (round 1): 835 to 992px/s if normal, 1073 to 1274px/s if fast
  * chances of appearance:
    + round 1: 0%
    + round 2: 20%
    + round 3: 35%
    + round 4: 40%
    + round 5: 45%

A duck has 70% of chance of appearing on the right side of the screen; speed increases by .5 every round; **+300 bonus** points if the round is 4 or 5.\
How does the game determine if a duck will be normal or fast:
- round 1: 60% normal, 40% fast
- round 2: 40% normal, 60% fast
- round 3: 20% normal, 80% fast
- round 4 & 5: 10% normal, 90% fast

There's no minimum score required for finishing a round.
### Dog Revenge
![Screenshot of the dog revenge mode](assets/images/myhunter_dog_revenge.png)\
This gamemode can be triggered by doing a specific action in the *Classic* mode.
*Dog Revenge* is the perfect game mode for frustrated players who hate that dog that may have been haunting them.\
Be careful to your *ammo*: **you only have one for this gamemode**!\
Dog types:
- mocking dog
  * **500 points**
  * 1 life
  * wait time (when he stops going up before going down): 0.35s (-0.05s for each round after the first one)
  * chances of appearance:
    + round 1: 50%
    + round 2: 30%
    + round 3: 20%
    + round 4 & 5: 10%
- jumping dog
  * **1000 points**
  * 1 life
  * jump time: 2.0s (-0.25s for each round after the first one)
  * chances of appearance:
    + round 1: 50%
    + round 2: 70%
    + round 3: 80%
    + round 4 & 5: 90%

A dog has a random chance of appearing anywhere on the screen between 100 and 1000px.
### Extended
The *Extended* mode is an extension of the *Classic* mode: it adds **2 brand-new never seen before** duck types!\
In addition to the three classic ducks:
- metal duck
  * **250 points** per hit
  * 3 lifes
  * speed (round 1): 365 to 522px/s (can't be fast)
  * chances of appearance: see below
- evil duck
  * **-200 points**
  * 1 life
  * speed (round 1): 1274 to 1475px/s (only fast)
  * chances of appearance: see below
  * it is very hard to tell the evil duck from the red duck
  * if you let it fly away, it will not break your perfect round, but if you shoot at it, it will

Chances of appearance:
- round 1: 25% (black), 25% (blue), 25% (red), 15% (metal), 10% (evil)
- round 2: 20% (black), 20% (blue), 25% (red), 20% (metal), 15% (evil)
- round 3: 15% (black), 20% (blue), 25% (red), 25% (metal), 15% (evil)
- round 4 & 5: 10% (black), 10% (blue), 30% (red), 25% (metal), 15% (evil)

Chances of appearing on the left or the right side of the screen, of being normal or fast, and the speed increase are the same as the *Classic Mode*;
**+300 bonus points** for classic ducks, **+100** per hit for metal ducks, and **-300 malus points** for evil ducks, if the round is 4 or 5.
No minimum score required for finishing a round.
### Infinite
The *Infinite* mode is just the *Classic* mode without limit. Well, if you miss a single duck, it stops.
But if you're good enough, you can play **infinitely**.\
Ducks use the same stats, except for these:
- **+300 bonus points** after shooting at 10 ducks
- speed is calculated from a random number added to the number of ducks shot divided by 5
- chances of appearance: 20% (black), 40% (blue), 40% (red)
### In general
For each gamemode, you gain **10000 points** if you shoot at 10 ducks or dogs in a round (which is the maximum enemies you cant shoot at in a round).\
For *Classic*, *Extended* and *Infinite*: ducks fly away after a short period of time, for example:
- *Classic*, *Extended*: 10.0s (round 1), -1.5s for each round
- *Infinite*: 8.0s

Your high scores for each gamemode are written in the `stats.txt` file at the root of the project.
## Options
![Screenshot of the options screen](assets/images/myhunter_options.png)\
In the options (coming from the title screen or the pause menu), you can change some parameters:
- window size: 800\*600px (I don't recommend), 1280\*720px, 1920\*1080px
- framerate: 10 to 60fps
- sound effects volume: 0 to 100%
- music volume: 0 to 100%

## Music and sound effects
The following files were arranged by myself by recording guitars, bass and drums:
- title.wav
- game_start.wav
- duck_caught.wav
- score.wav
- score_perfect.wav
- clear.wav
- game_over.wav

The other sound effects are from the original **Duck Hunt**.
## How to launch the game
Simply download the archive, unzip it, and enter these lines in a terminal (you need to be at the root of the project):\
Compilation: `make` (or `make all clean` to remove the unwanted binary files)\
Launch: `./my_hunter`
## Commands
- [**arrow up**], [**arrow down**]: navigate in menus
- \[**enter**]: confirm selection
- \[**mouse click**]: shoot at enemies
- \[**space**]: skip cutscene