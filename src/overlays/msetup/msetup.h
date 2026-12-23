#ifndef MSETUP_H
#define MSETUP_H

// Game setup, shown on the Star Lift. Tumble asks the questions before a game starts. The overlay
// event picks the setup type (msetup_Type):
//   0 party game on a board (called Battle Royal in the English messages)
//   1 duel game
//   2 introduction to a story mode board game
//   3 introduction to a story mode duel
//   4 setup before story mode: character, level and Mini-Game setting
//   5 Mini-Game Room
//   6 Mini-Game Room for one player with the story mode character
//   7 introduction to the party rule explanation
//   8 introduction to the duel rule explanation
// The setup questions are numbered steps. A type's step list asks msetup_StepProc to run one by
// writing msetup_StepNo, and reads the answer from msetup_StepResult.
//
// The choices are kept in msetup_Sel. msetup_Pads, msetup_Chrs, msetup_CpuLevels and the names
// after them are other views of the same bytes. A CPU level of 0xFF means a human player. The
// handicap is a star count in party games and a starting level from 1 to 5 in duels.
//
// Point names are names of parts inside models. Some are Japanese: yowai (weak), futuu (normal),
// tuyoi (strong), s_tuyoi (super strong), zenin (everyone), kobetu (one by one), mugen (no
// limit), hari (needle).

#endif
