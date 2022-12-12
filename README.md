# TAKUZU GAME - group: 04f

 _Co-ownen by __[Godbert Paul](https://gitlab.emi.u-bordeaux.fr/pgodbert)__, __[Senichault Kimia](https://gitlab.emi.u-bordeaux.fr/ksenichault)__, __[Tardiou Gabriel](https://gitlab.emi.u-bordeaux.fr/gtardiou)__. Enjoy~ !_



## Project Description

### This is project is an implementation of the board game Takuzu :

<sub> RULES : Given a grid of squares, you must fill it with zeros and ones. Some squares are initially provided as clues and are immutable. You must complete the remaining empty squares, according to the following rules.

- Each row and column must contain the same number of zeros and ones.
- No row or column may contain three consecutive squares of the same number.

Some game also include an extra rule (named uniqueness), stating that no two rows or two columns may contain the same exact sequence of zeros and ones. (A row and a column can match, though.) But we will not consider ths rule here.

Moreover, we will limit our game to square grid of size 6x6.

This puzzle is known under several names including Takuzu, Tohu-Wa-Vohu, Binairo or Unruly. There are some variations in the symbols used for this game, as for instance X and O letters, white and black colours, though 0 and 1 are the most common symbols used.

You can try this game here.

By convention, the square in the i-th row and j-th column of the grid is referred to as the coordinate (i,j), and the coordinate (0,0) corresponds to the top left corner (like in matrices).

The squares are stored as an C array in memory using row-major storage.

In summary, the game uses 5 different square states, that can be printed in a terminal as a single character:

- empty (' '),
- zero/white ('w'),
- one/black ('b'),
- immutable zero/white ('W'),
- immutable one/black ('B').

Note that immutable squares are represented with an uppercase character.</sub>

## VERSIONING

### This project has multiple versions:

#### V1 :

<sub> contains all the basis of the game, 6x6 grid and fully playable text version as described above </sub>

#### V2 :

<sub> this V2 adds a lot of features to the existing like :

- The ability to chose the precise size of the grid
- The ability to undo & redo moves
- The ability to make the grid wrap around it-self (in a torus fashion)
- The ability to take in account the rule stating that each and every lines must be different from one-another
</sub>
## TESTS
<sub> FUNCTION TEST DISTRIBUTION </sub>

__Pol:__


- [X] game_new      <sub>game.h</sub>
- [X] game_new_empty        <sub>game.h</sub>
- [X] game_copy     <sub>game.h</sub>
- [X] game_equal        <sub>game.h</sub>
- [X] game_delete       <sub>game.h</sub>
- [X] game_set_square       <sub>game.h</sub>
- [X] game_get_square       <sub>game.h</sub>

__Gabbyy:__
- [X] game_get_number       <sub>game.h</sub>
- [X] game_get_next_square      <sub>game.h</sub>
- [X] game_get_next_number      <sub>game.h</sub>
- [x] game_is_empty     <sub>game.h</sub>
- [x] game_is_immutable     <sub>game.h</sub>
- [X] game_has_error        <sub>game.h</sub>
- [x] game_check_move       <sub>game.h</sub>

__Kimia:__
- [X] game_play_move        <sub>game.h</sub>
- [X] game_is_over      <sub>game.h</sub>
- [X] game_restart      <sub>game.h</sub>
- [X] game_print        <sub>game_aux.h</sub>
- [X] game_default      <sub>game_aux.h</sub>
- [X] game_default_solution     <sub>game_aux.h</sub>




## GAME
<sub> FUNCTION GAME DISTRIBUTION </sub>

__Pol:__


- [ ] game_new      <sub>game.h</sub>
- [ ] game_new_empty        <sub>game.h</sub>
- [ ] game_copy     <sub>game.h</sub>
- [ ] game_equal        <sub>game.h</sub>
- [ ] game_delete       <sub>game.h</sub>
- [ ] game_set_square       <sub>game.h</sub>
- [ ] game_get_square       <sub>game.h</sub>

__Gabbyy:__
- [ ] game_get_number       <sub>game.h</sub>
- [ ] game_get_next_square      <sub>game.h</sub>
- [ ] game_get_next_number      <sub>game.h</sub>
- [ ] game_is_empty     <sub>game.h</sub>
- [ ] game_is_immutable     <sub>game.h</sub>
- [ ] game_has_error        <sub>game.h</sub>
- [ ] game_check_move       <sub>game.h</sub>

__Kimia:__
- [ ] game_play_move        <sub>game.h</sub>
- [ ] game_is_over      <sub>game.h</sub>
- [ ] game_restart      <sub>game.h</sub>
- [ ] game_print        <sub>game_aux.h</sub>
- [ ] game_default      <sub>game_aux.h</sub>
- [ ] game_default_solution     <sub>game_aux.h</sub>
