# TAKUZU GAME - group: 04f

 _Co-ownen by __[Godbert Paul](https://gitlab.emi.u-bordeaux.fr/pgodbert)__, __[Senichault Kimia](https://gitlab.emi.u-bordeaux.fr/ksenichault)__, __[Tardiou Gabriel](https://gitlab.emi.u-bordeaux.fr/gtardiou)__. Enjoy~ !_



## PROJECT DESCRIPTION
---

### This project is an implementation of the board game Takuzu :

<sub> RULES : Given a grid of squares, you must fill it with zeros and ones. Some squares are initially provided as clues and are immutable. You must complete the remaining empty squares, according to the following rules.

- Each row and column must contain the same number of zeros and ones.
- No row or column may contain three consecutive squares of the same number.

Some game also include an extra rule (named uniqueness), stating that no two rows or two columns may contain the same exact sequence of zeros and ones. (A row and a column can match, though.) But we will not consider ths rule here.

Moreover, we will limit our game to square grid of size 10x10.
Please note that the number of rows and columns may be different, but they must be even numbers.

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
---

### This project has multiple versions:

#### V1 :

contains all the basis of the game, 6x6 grid and fully playable text version as described above

#### V2 :

this V2 adds a lot of features to the existing like :

- The ability to chose the precise size of the grid
- The ability to undo & redo moves
- The ability to make the grid wrap around it-self (in a torus fashion)
- The ability to take in account the rule stating that each and every lines and columns must be different from one-another

##### SAVES SUPPORT : 

- The ability to save your game in a file
- The ability to load a specific game form a previous save file

##### SOLVER :

- The ability to solve the games using a custom made solver with two option :
    - Compute the number of available solution for a given game
    - solve a given game and either display the result in the terminal or save it in a file

##### GUI :

the version 2 also implements a GUI which make the game a lot more fun to play !

## HOW TO USE IT
---

### Step 1 : grab the version you need

First, clone the project and switch on the version your heart desires ( V1 or V2 ) by using the following command:

```$ git switch [V1/V2]```

once that's done, you're ready for step 2 :

### Step 2 : compile your version of the project

First, navigate to the build directory

```$ cd build```

Then using cmake, compile your freshly acquired version of the project :

``$ cmake .. ; make``

### Step 3 : PLAY !

Now that the game is compiled and ready to use, you should go ahead and try it !

to do so, execture the file game_text like so:

``$./game_text``

this will create a new instance of the default game

if you want to play a custom game, you can alway specify it like so :

``$./game_text [path to the game save file]``

you should have full access to the textual mode of the game, ENJOY~ !!

otherwise, you can also open the GUI, like so:

``$./game_sdl``

this will create a new instance of the default game

if you want to play a custom game, you can alway specify it like so :

``$./game_sdl [path to the game save file]``

you should have full access to the graphic interface for the game, ENJOY~ !!

## TESTING:
---

### for those wanting to tinker a litle bit, this project comes with mutiples test unit

after compilation, you'll be able exectute those tests using the following command :

``$make test``

this will provide you a complete feedback for all function tested, a success rate and the time spent running those tests
please feel free to add your own tests, either in a separate file or inside one of the many files already defined :

- game_test_gtardiou.c
- game_test_ksenichault.c
- game_test_pgodbert.c
- game_test_ext.c