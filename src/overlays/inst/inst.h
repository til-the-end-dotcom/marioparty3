#ifndef INST_H
#define INST_H

// The explanation screen shown before a minigame (overlay inst). It shows the minigame's name,
// a preview picture, the players' icons and pages of rules read out by a host: Tumble for most
// types, a Goomba for some, and another host for item minigames. A turns the page, Start plays
// the minigame and R offers practice.
//
// inst_minigameType is the minigame table's type. It decides who may control the screen (all
// four players, players 0 and 1 of inst_playerOrder for type 4, only player 0 for types 5 to 8),
// which host appears and which hooks in the scene carry icons.
//
// The scene, the icons, the window and the host each run in their own process, which calls a
// function pointer every frame. They signal each other with inst_turnStart, inst_turnDone,
// inst_titleStart and inst_windowOpen.

#endif
