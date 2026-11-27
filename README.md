# Dinosaur Survival

This is my text game made in C++.
It's simple. You crash on an island with some dinos, and you just need to stay alive and call for help :)

## Download
You can just download the game from the release:

[Download for Windows](https://github.com/hamzasayed596/dinosaur_survival/releases/latest)

This works on Windows only. If Windows shows "Windows protected your PC", click "More info" and then "Run anyway".

## If you want to build it
You can open the terminal in this folder and type:

    g++ -std=c++17 -O2 -o dinosaur_survival main.cpp util.cpp item.cpp skill.cpp dino.cpp quest.cpp player.cpp encounter.cpp map.cpp shop.cpp explore.cpp site.cpp save.cpp game.cpp

### And then run it with:
Windows:

    .\dinosaur_survival.exe

Linux or Mac:

    ./dinosaur_survival

## How to play
- Type the number of the option and press Enter.
- When you move, use W A S D. You can write many letters at once, like ddss. Q goes back.
- You will get tired. Go to Rest and sleep when your stamina is low.
- Eat and drink before you get too hungry or thirsty.
- When you see a dinosaur you can watch, move away, hide, run, use an item, use a tool or fight. Fighting a big one is a bad idea!
- Throwing a rock to make it look away is a good trick.

## The goal
- Find your friends (Jack, Sarah, Alex, Emily and Mark).
- Fix the radio.
- Turn on the power and open the gate.
- Go to the radio station and call for help.

There are 4 endings. Try to get the best one.

## Saving
You can save in 3 slots. The files are slot1.sav, slot2.sav and slot3.sav. They are saved in the folder where you run the game.
Saves from my old game (Dungeon Master) do not work.

## Files
- main.cpp - starts the game
- game.cpp - main menu and the game loop
- player.cpp - the player, items, crafting
- encounter.cpp - what happens when you meet a dinosaur
- dino.cpp - the dinosaurs
- site.cpp - places, survivors and endings
- explore.cpp - the buildings, tunnel and random events
- map.cpp - the island map
- save.cpp - saving and loading
- the other files are small helpers (items, skills, quests, shop, util)