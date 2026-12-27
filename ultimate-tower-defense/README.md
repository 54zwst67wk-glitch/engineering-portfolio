# Ultimate Tower Defense

Third-year Object-Oriented Software Development project at North-West University.

Players place and upgrade towers to defend against waves of enemies. Each tower inherits position, range and upgrade logic from the abstract `Defense` class. Basic, Fire, Frost, Splash and Bomb towers implement their own `attack()` and `render()` methods.

## Run locally

1. Open [final.pro](final.pro) in Qt Creator with a Qt 5 desktop kit, a C++11 compiler and Qt Widgets, Multimedia and Network.
2. Run qmake, build and launch the application.
3. Choose **Single Player**, select a map and click **Play Map**. To play over a local network, select **Host Game** on one computer and **Join Game** on another.

## Code guide

- [Defense.cpp](Defense.cpp) implements the tower behaviours.
- [gamestate.cpp](gamestate.cpp) tracks health, gold, collisions and upgrades.
- [gameview.cpp](gameview.cpp) handles drawing and user input.
- [networkmanager.cpp](networkmanager.cpp) uses UDP for discovery and TCP for communication.

The original project references a missing wave-start sound, so that cue may be silent. This copy corrects header filename case for case-sensitive systems. It has not been rebuilt here.
